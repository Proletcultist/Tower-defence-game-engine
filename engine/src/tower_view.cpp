#include "engine/tower_view.h"

#include <utility>

#include "engine/texture.h"

namespace engine {
TowerView::TowerView(EngineTowerSpot &towerSpot,
                     OpenActionsMenu openActionsMenuForTower)
    : towerSpot_(towerSpot),
      openActionsMenuForTower_(std::move(openActionsMenuForTower)) {
    refresh();
}

void TowerView::refresh() noexcept {
    position_ = {static_cast<float>(towerSpot_.getX()),
                 static_cast<float>(towerSpot_.getY())};
    displayedTowerType_ = towerSpot_.getTowerType();
}

bool TowerView::handleInput() const {
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
        !CheckCollisionPointCircle(GetMousePosition(), position_,
                                   renderer::Renderer::spotRadius))
        return false;

    openActionsMenu();
    return true;
}

renderer::TowerData TowerView::renderData() const noexcept {
    const auto *texture = displayedTowerType_ ? displayedTowerType_->texture
                                              : towerSpot_.getTexture();

    return {position_, displayedTowerType_ != nullptr,
            texture ? texture->image : Texture2D{}};
}

void TowerView::openActionsMenu() const {
    if (openActionsMenuForTower_)
        openActionsMenuForTower_(towerSpot_);
}
} // namespace engine
