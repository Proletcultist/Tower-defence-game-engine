#include "engine/combat_system.h"

#include <algorithm>
#include <cmath>
#include <limits>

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

        if (!tower || !tower->damageType ||
            tower->damageType->kind != DamageKind::InstantReach)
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

        applyDamage(*target, damage);
        active.setCooldownTimer(tower->cooldown);
    }

    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
                                 [this](const Enemy &enemy) {
                                     return checkEnemyDeath(enemy);
                                 }),
                  enemies.end());
}
} // namespace engine