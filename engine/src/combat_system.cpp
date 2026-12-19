#include "engine/combat_system.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>
#include <utility>

namespace engine {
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

            // secs -> msecs
            instance.remainingTime = poison->poisoningDuration / 1000.0;
            instance.tickTimer = poison->poisoningRate / 1000.0;
        } else if (const auto *slow = dynamic_cast<const Slowness *>(effect)) {
            if (!slow->slownessDuration)
                continue;

            // same here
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

        const auto &multipliers = target->getType().effectMultipliers;
        double damage = 0;

        for (const auto *effect : tower->damageType->effects) {
            if (const auto *hit = dynamic_cast<const Damage *>(effect)) {
                const auto it = multipliers.find(effect);

                damage +=
                    hit->damage * (it == multipliers.end() ? 1.0 : it->second);
            }
        }

        if (tower->damageType->kind == DamageKind::InstantReach) {
            applyDamage(*target, damage);
            applyLastingEffects(*target, *tower->damageType);
        } else {
            std::unique_ptr<Projectile> projectile;

            if (tower->damageType->kind == DamageKind::HomingProjectile) {
                projectile = std::make_unique<HomingProjectile>(enemies);
                projectile->speed = 350.0;
            } else {
                auto regular = std::make_unique<RegularProjectile>();

                regular->targetX = target->state.x;
                regular->targetY = target->state.y;
                regular->speed = 1200.0;

                projectile = std::move(regular);
            }

            projectile->x = spot.getX();
            projectile->y = spot.getY();
            projectile->targetId = target->id;
            projectile->damage = damage;
            projectile->damageType = tower->damageType;

            game_.getProjectiles().push_back(std::move(projectile));
        }

        active.setCooldownTimer(tower->cooldown);
    }

    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
                                 [this](const Enemy &enemy) {
                                     return checkEnemyDeath(enemy);
                                 }),
                  enemies.end());
}

void CombatSystem::processProjectilesCollision(double deltaTime) {
    if (deltaTime <= 0)
        return;

    auto &projectiles = game_.getProjectiles();
    auto &enemies = game_.getEnemies();

    for (auto it = projectiles.begin(); it != projectiles.end();) {
        const auto &projectile = **it;

        auto target = std::find_if(enemies.begin(), enemies.end(),
                                   [&](const Enemy &enemy) {
                                       return enemy.id == projectile.targetId &&
                                              !checkEnemyDeath(enemy);
                                   });

        const auto [targetX, targetY] = projectile.getTarget();

        const bool hit = target != enemies.end() &&
                         std::hypot(target->state.x - projectile.x,
                                    target->state.y - projectile.y) <= 15.0;

        if (hit) {
            applyDamage(*target, projectile.damage);

            if (projectile.damageType)
                applyLastingEffects(*target, *projectile.damageType);
        }

        if (hit || target == enemies.end() ||
            (projectile.x == targetX && projectile.y == targetY)) {
            it = projectiles.erase(it);
        } else {
            it++;
        }
    }

    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
                                 [this](const Enemy &enemy) {
                                     return checkEnemyDeath(enemy);
                                 }),
                  enemies.end());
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

    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
                                 [this](const Enemy &enemy) {
                                     return checkEnemyDeath(enemy);
                                 }),
                  enemies.end());
}
} // namespace engine