#pragma once

namespace engine {
class MovementSystem {
public:
  void moveEnemies(double deltaTime);
  void moveProjectiles(double deltaTime);
};
} // namespace engine