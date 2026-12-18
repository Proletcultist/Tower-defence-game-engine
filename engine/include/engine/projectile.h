#pragma once

#include <utility>

namespace engine {
struct Projectile {
    virtual ~Projectile() = default;

    virtual std::pair<double, double> getTarget() const noexcept = 0;

    double x = 0.0;
    double y = 0.0;
    double speed = 0.0;
    double damage = 0.0;
};

struct RegularProjectile : Projectile {
    double targetX = 0.0;
    double targetY = 0.0;

    std::pair<double, double> getTarget() const noexcept override {
        return {targetX, targetY};
    }
};
} // namespace engine