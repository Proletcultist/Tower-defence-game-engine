#pragma once

#include "engine/game_state.h"

namespace engine {
class CombatSystem {
  public:
    explicit CombatSystem(GameState &game) : game_(game) {}

    void processAttacks(double deltaTime);
    void processProjectilesCollision(double deltaTime);
    void updateEffects(double deltaTime);
    void applyDamage(Enemy &enemy, double damage);
    bool checkEnemyDeath(const Enemy &enemy) const;
    void rewardPlayer(const Enemy &enemy);

  private:
    void applyLastingEffects(Enemy &enemy, const DamageType &type);

    GameState &game_;
};
} // namespace engine