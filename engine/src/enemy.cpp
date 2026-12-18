#include "engine/enemy.h"

#include <stdexcept>

namespace engine {
Enemy Enemy::createEnemy(const EnemyType &enemyType, const EnemyPath &path) {
  if (path.waypoints.empty())
    throw std::invalid_argument("Enemy path must contain a waypoint");

  Enemy enemy;
  enemy.type_ = &enemyType;
  enemy.maxHP = enemyType.HPs;
  enemy.speed = enemyType.speed;
  enemy.state.setCurrentHP(enemy.maxHP);

  const auto &[x, y] = path.waypoints.front();
  enemy.state.x = x;
  enemy.state.y = y;
  enemy.state.waypointIndex = 1;

  return enemy;
}

const EnemyType &Enemy::getType() const noexcept { return *type_; }
} // namespace engine