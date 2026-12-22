#pragma once

#include "engine/game_state.h"

namespace engine {
class CombatSystem {
  public:
    explicit CombatSystem(GameState &game) : game_(game) {}

    void processAttacks(double deltaTime);
    void processProjectilesCollision(double deltaTime);
    void updateEffects(double deltaTime);
    void applyAbility(const EngineAbility &ability,
                      std::pair<double, double> position);
    void applyDamage(Enemy &enemy, double damage);
    bool checkEnemyDeath(const Enemy &enemy) const;
    void rewardPlayer(const Enemy &enemy);

  private:
    void applyDamageType(Enemy &enemy, const DamageType &type);
    Enemy *enemyAt(std::pair<double, double> position);
    void spawnProjectile(const DamageType &type,
                         std::pair<double, double> origin,
                         std::pair<double, double> destination,
                         const Enemy *target);
    void removeDeadEnemies();
    void applyLastingEffects(Enemy &enemy, const DamageType &type);

    GameState &game_;
};
} // namespace engine
