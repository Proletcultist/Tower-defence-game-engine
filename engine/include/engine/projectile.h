#pragma once

#include <cstdint>
#include <utility>
#include <vector>

#include "engine/enemy.h"

namespace engine {
struct DamageType;

struct Projectile {
    virtual ~Projectile() = default;

    virtual std::pair<double, double> getTarget() const noexcept = 0;

    double x = 0.0;
    double y = 0.0;
    double speed = 0.0;
    double damage = 0.0;
    uint32_t targetId = 0;

    const DamageType *damageType = nullptr;
};

struct RegularProjectile : Projectile {
    double targetX = 0.0;
    double targetY = 0.0;

    std::pair<double, double> getTarget() const noexcept override {
        return {targetX, targetY};
    }
};

struct HomingProjectile : Projectile {
    explicit HomingProjectile(const std::vector<Enemy> &enemies)
        : enemies_(enemies) {}

    std::pair<double, double> getTarget() const noexcept override {
        for (const auto &enemy : enemies_) {
            if (enemy.id == targetId)
                return {enemy.state.x, enemy.state.y};
        }

        return {x, y};
    }

  private:
    const std::vector<Enemy> &enemies_;
};
} // namespace engine