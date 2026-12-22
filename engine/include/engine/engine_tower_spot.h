#pragma once

#include <cstdint>
#include <vector>

#include "engine/tower_type.h"

namespace engine {
class EngineTowerSpot {
  public:
    EngineTowerSpot(uint32_t id, double x, double y,
                    std::vector<TowerOption> buildableTowers = {});

    uint32_t getId() const noexcept;
    double getX() const noexcept;
    double getY() const noexcept;

    const std::vector<TowerOption> &getBuildableTowers() const noexcept;
    bool hasTower() const noexcept;
    const TowerType *getTowerType() const noexcept;
    void setTowerType(const TowerType *type) noexcept;
    void removeTower() noexcept;

    double getCooldownTimer() const noexcept;
    void setCooldownTimer(double cooldownTimer) noexcept;

    const Texture *getTexture() const noexcept { return texture_; }

    void setTexture(const Texture *texture) noexcept { texture_ = texture; }

  private:
    uint32_t id_;
    double x_;
    double y_;
    std::vector<TowerOption> buildableTowers_;
    const TowerType *towerType_ = nullptr;
    double cooldownTimer_ = 0.0;
    const Texture *texture_ = nullptr;
};
} // namespace engine
