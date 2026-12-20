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

void MovementSystem::moveProjectiles(double deltaTime) {
    if (deltaTime <= 0)
        return;

    for (auto &projectile : game_.getProjectiles()) {
        const auto [targetX, targetY] = projectile->getTarget();

        const double dx = targetX - projectile->x;
        const double dy = targetY - projectile->y;

        const double distance = std::hypot(dx, dy);
        const double step = projectile->speed * deltaTime;

        if (distance <= step) {
            projectile->x = targetX;
            projectile->y = targetY;
        } else if (step > 0) {
            projectile->x += dx * step / distance;
            projectile->y += dy * step / distance;
        }
    }
}
} // namespace engine