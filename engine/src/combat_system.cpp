#include "engine/combat_system.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>
#include <utility>

namespace engine {
namespace {
constexpr double projectileSpeed = 1200.0;
constexpr double homingSpeed = 350.0;
constexpr uint32_t groundTargetId = 0;

double calculateDamage(const Enemy &enemy, const DamageType &type) {
    const auto &multipliers = enemy.getType().effectMultipliers;
    double damage = 0.0;

    for (const auto *effect : type.effects) {
        if (const auto *hit = dynamic_cast<const Damage *>(effect)) {
            const auto it = multipliers.find(effect);
            damage += hit->damage * (it == multipliers.end() ? 1.0 : it->second);
        }
    }

    return damage;
}
}

bool CombatSystem::checkEnemyDeath(const Enemy &enemy) const {
    return enemy.state.getCurrentHP() <= 0;
}

void CombatSystem::rewardPlayer(const Enemy &enemy) {
    const int64_t balance =
        static_cast<int64_t>(game_.getMoney()) + enemy.getType().reward;

    game_.setMoney(
        std::min<int64_t>(balance, std::numeric_limits<int32_t>::max()));
}

void CombatSystem::applyDamage(Enemy &enemy, double damage) {
    if (damage <= 0 || checkEnemyDeath(enemy))
        return;

    enemy.state.setCurrentHP(
        std::max(0.0, enemy.state.getCurrentHP() - damage));

    if (checkEnemyDeath(enemy))
        rewardPlayer(enemy);
}

void CombatSystem::applyDamageType(Enemy &enemy, const DamageType &type) {
    applyDamage(enemy, calculateDamage(enemy, type));
    applyLastingEffects(enemy, type);
}

void CombatSystem::applyLastingEffects(Enemy &enemy, const DamageType &type) {
    if (checkEnemyDeath(enemy))
        return;

    auto &active = enemy.state.activeEffects;
    const auto &multipliers = enemy.getType().effectMultipliers;

    for (const auto *effect : type.effects) {
        const auto m = multipliers.find(effect);

        if (m != multipliers.end() && m->second <= 0)
            continue;

        EffectInstance instance;
        instance.effect = effect;

        if (const auto *poison = dynamic_cast<const Poisoning *>(effect)) {
            if (!poison->poisoningRate || !poison->poisoningDuration)
                continue;

            instance.remainingTime = poison->poisoningDuration / 1000.0;
            instance.tickTimer = poison->poisoningRate / 1000.0;
        } else if (const auto *slow = dynamic_cast<const Slowness *>(effect)) {
            if (!slow->slownessDuration)
                continue;

            instance.remainingTime = slow->slownessDuration / 1000.0;
        } else {
            continue;
        }

        auto it = std::find_if(active.begin(), active.end(),
                               [effect](const EffectInstance &instance) {
                                   return instance.effect == effect;
                               });

        if (it == active.end())
            active.push_back(instance);
        else
            it->remainingTime = instance.remainingTime;
    }
}

Enemy *CombatSystem::enemyAt(std::pair<double, double> position) {
    const auto [x, y] = position;
    Enemy *nearest = nullptr;
    double nearestDistance = EngineAbility::damageTargetRadius;

    for (auto &enemy : game_.getEnemies()) {
        const double distance = std::hypot(enemy.state.x - x, enemy.state.y - y);
        if (!checkEnemyDeath(enemy) && distance <= nearestDistance) {
            nearest = &enemy;
            nearestDistance = distance;
        }
    }
    return nearest;
}

void CombatSystem::spawnProjectile(const DamageType &type,
                                   std::pair<double, double> origin,
                                   std::pair<double, double> destination,
                                   const Enemy *target) {
    std::unique_ptr<Projectile> projectile;
    if (type.kind == DamageKind::HomingProjectile && target) {
        projectile = std::make_unique<HomingProjectile>(game_.getEnemies());
        projectile->speed = homingSpeed;
    } else {
        auto regular = std::make_unique<RegularProjectile>();
        regular->targetX = destination.first;
        regular->targetY = destination.second;
        regular->speed = projectileSpeed;
        projectile = std::move(regular);
    }

    projectile->x = origin.first;
    projectile->y = origin.second;
    projectile->targetId = target ? target->id : groundTargetId;
    projectile->damage = target ? calculateDamage(*target, type) : 0.0;
    projectile->damageType = &type;
    game_.getProjectiles().push_back(std::move(projectile));
}

void CombatSystem::applyAbility(const EngineAbility &ability,
                                std::pair<double, double> position) {
    const auto *type = ability.getDamageType();
    if (!type)
        return;

    if (type->kind == DamageKind::InstantReach) {
        if (auto *target = enemyAt(position)) {
            applyDamageType(*target, *type);
            removeDeadEnemies();
        }
    } else {
        const auto *target = type->kind == DamageKind::HomingProjectile
                                 ? enemyAt(position)
                                 : nullptr;
        spawnProjectile(*type, {position.first, 0.0}, position, target);
    }
}

void CombatSystem::processAttacks(double deltaTime) {
    auto &enemies = game_.getEnemies();

    for (const auto &spot : game_.getTowerSpots()) {
        const auto *tower = spot.getTowerType();

        if (!tower || !tower->damageType)
            continue;

        auto &active = game_.getTowerSpot(spot.getId());
        active.setCooldownTimer(active.getCooldownTimer() - deltaTime);

        if (active.getCooldownTimer() > 0)
            continue;

        auto target = std::find_if(
            enemies.begin(), enemies.end(), [&](const Enemy &enemy) {
                return !checkEnemyDeath(enemy) &&
                       std::hypot(enemy.state.x - spot.getX(),
                                  enemy.state.y - spot.getY()) <=
                           tower->attackRange;
            });

        if (target == enemies.end())
            continue;

        const auto &type = *tower->damageType;
        if (type.kind == DamageKind::InstantReach) {
            applyDamageType(*target, type);
        } else {
            spawnProjectile(type, {spot.getX(), spot.getY()},
                            {target->state.x, target->state.y}, &*target);
        }

        active.setCooldownTimer(tower->cooldown);
    }

    removeDeadEnemies();
}

void CombatSystem::processProjectilesCollision(double deltaTime) {
    if (deltaTime <= 0)
        return;

    auto &enemies = game_.getEnemies();
    std::erase_if(game_.getProjectiles(), [&](const auto &entry) {
        const auto &projectile = *entry;
        const auto [targetX, targetY] = projectile.getTarget();
        const bool reachedTarget =
            projectile.x == targetX && projectile.y == targetY;

        if (projectile.targetId == groundTargetId) {
            if (!reachedTarget)
                return false;
            if (auto *target = enemyAt({targetX, targetY});
                target && projectile.damageType)
                applyDamageType(*target, *projectile.damageType);
            return true;
        }

        const auto target =
            std::ranges::find(enemies, projectile.targetId, &Enemy::id);
        if (target == enemies.end() || checkEnemyDeath(*target))
            return true;

        const bool hit = std::hypot(target->state.x - projectile.x,
                                    target->state.y - projectile.y) <= 15.0;
        if (hit) {
            applyDamage(*target, projectile.damage);
            if (projectile.damageType)
                applyLastingEffects(*target, *projectile.damageType);
        }
        return hit || reachedTarget;
    });

    removeDeadEnemies();
}

void CombatSystem::updateEffects(double deltaTime) {
    if (deltaTime <= 0)
        return;

    constexpr double eps = 1e-9;
    auto &enemies = game_.getEnemies();

    for (auto &enemy : enemies) {
        auto &active = enemy.state.activeEffects;
        const auto &multipliers = enemy.getType().effectMultipliers;

        double speedFactor = 1.0;

        for (auto it = active.begin(); it != active.end();) {
            const double dt = std::min(deltaTime, it->remainingTime);
            const auto m = multipliers.find(it->effect);
            const double k = m == multipliers.end() ? 1.0 : m->second;

            if (const auto *poison =
                    dynamic_cast<const Poisoning *>(it->effect)) {
                it->tickTimer -= dt;

                while (poison->poisoningRate && it->tickTimer <= eps &&
                       !checkEnemyDeath(enemy)) {
                    applyDamage(enemy, poison->damage * k);
                    it->tickTimer += poison->poisoningRate / 1000.0;
                }
            } else if (const auto *slow =
                           dynamic_cast<const Slowness *>(it->effect)) {
                const double slowdown =
                    std::clamp((1.0 - slow->multiplier) * k, 0.0, 1.0);
                speedFactor =
                    std::min(speedFactor, 1.0 - slowdown * dt / deltaTime);
            }

            it->remainingTime -= dt;

            if (it->remainingTime <= eps)
                it = active.erase(it);
            else
                it++;
        }

        enemy.speed = enemy.getType().speed * speedFactor;
    }

    removeDeadEnemies();
}

void CombatSystem::removeDeadEnemies() {
    std::erase_if(game_.getEnemies(), [this](const Enemy &enemy) {
        return checkEnemyDeath(enemy);
    });
}
} // namespace engine
