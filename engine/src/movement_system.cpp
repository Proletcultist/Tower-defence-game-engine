#include "engine/movement_system.h"

#include <algorithm>
#include <cmath>

namespace engine {
void MovementSystem::moveEnemies(double deltaTime) {
    const auto *wave = game_.getCurrentWave();

    if (!wave || deltaTime <= 0 || game_.getBaseHP() <= 0)
        return;

    auto &enemies = game_.getEnemies();

    for (auto it = enemies.begin(); it != enemies.end();) {
        auto &state = it->state;
        const auto &points = wave->paths.at(it->pathIndex).path->waypoints;

        double distanceLeft = it->speed * deltaTime;

        while (static_cast<std::size_t>(state.waypointIndex) < points.size()) {
            const auto &[x, y] = points[state.waypointIndex];

            const double dx = x - state.x;
            const double dy = y - state.y;
            const double distance = std::hypot(dx, dy);

            if (distance > distanceLeft) {
                state.x += dx * distanceLeft / distance;
                state.y += dy * distanceLeft / distance;
                break;
            }

            state.x = x;
            state.y = y;

            distanceLeft -= distance;
            state.waypointIndex++;
        }

        if (static_cast<std::size_t>(state.waypointIndex) == points.size()) {
            const int damage = static_cast<int>(it->damage);

            game_.setBaseHP(std::max(0, game_.getBaseHP() - damage));
            it = enemies.erase(it);

            if (game_.getBaseHP() <= 0)
                break;
        } else {
            it++;
        }
    }
}
} // namespace engine