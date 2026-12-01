#include "engine/engine_tower_spot.h"

#include <algorithm>
#include <utility>

namespace engine {
EngineTowerSpot::EngineTowerSpot(uint32_t id, double x, double y,
                                 std::vector<TowerOption> buildableTowers)
    : id_(id), x_(x), y_(y), buildableTowers_(std::move(buildableTowers)) {}

uint32_t EngineTowerSpot::getId() const noexcept { return id_; }
double EngineTowerSpot::getX() const noexcept { return x_; }
double EngineTowerSpot::getY() const noexcept { return y_; }

const std::vector<TowerOption> &
EngineTowerSpot::getBuildableTowers() const noexcept {
  return buildableTowers_;
}

bool EngineTowerSpot::hasTower() const noexcept {
  return towerType_ != nullptr;
}

const TowerType *EngineTowerSpot::getTowerType() const noexcept {
  return towerType_;
}

void EngineTowerSpot::setTowerType(const TowerType *type) noexcept {
  towerType_ = type;
  cooldownTimer_ = 0.0;
}

void EngineTowerSpot::removeTower() noexcept { setTowerType(nullptr); }

double EngineTowerSpot::getCooldownTimer() const noexcept {
  return cooldownTimer_;
}

void EngineTowerSpot::setCooldownTimer(double cooldownTimer) noexcept {
  cooldownTimer_ = hasTower() ? std::max(0.0, cooldownTimer) : 0.0;
}
}
