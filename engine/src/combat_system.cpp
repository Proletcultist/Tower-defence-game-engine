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

        if (hit)
            applyDamage(*target, projectile.damage);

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
} // namespace engine