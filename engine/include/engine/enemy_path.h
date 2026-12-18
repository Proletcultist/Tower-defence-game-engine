#pragma once

#include <utility>
#include <vector>

namespace engine {
struct EnemyPath {
  std::vector<std::pair<double, double>> waypoints;
};
} // namespace engine