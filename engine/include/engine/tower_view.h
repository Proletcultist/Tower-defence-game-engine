#pragma once

#include <functional>

#include "engine/engine_tower_spot.h"
#include "raylib.h"
#include "renderer/renderer.h"

namespace engine {
class TowerView {
  public:
    using OpenActionsMenu = std::function<void(EngineTowerSpot &)>;

    // The spot must outlive the view; the callback forwards menu requests.
    explicit TowerView(EngineTowerSpot &towerSpot,
                       OpenActionsMenu openActionsMenuForTower = {});

    void refresh() noexcept;
    bool handleInput() const;
    renderer::TowerData renderData() const noexcept;

  private:
    void openActionsMenu() const;

    EngineTowerSpot &towerSpot_;
    OpenActionsMenu openActionsMenuForTower_;
    Vector2 position_{};
    const TowerType *displayedTowerType_ = nullptr;
};
} // namespace engine
