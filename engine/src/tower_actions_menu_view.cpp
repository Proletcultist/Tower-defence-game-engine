#include "engine/tower_actions_menu_view.h"

#include <algorithm>

#include "engine/game_size.h"

namespace engine {
constexpr float buttonWidth = 110.0f;
constexpr float buttonHeight = 30.0f;
constexpr float padding = 6.0f;
constexpr int fontSize = 18;

void TowerActionsMenuView::showForTower(EngineTowerSpot &towerSpot,
                                        bool canSell, bool canUpgrade) {
    openedFor_ = &towerSpot;
    canSell_ = canSell;
    canUpgrade_ = canUpgrade;
    isOpen_ = true;
}

void TowerActionsMenuView::close() noexcept {
    isOpen_ = false;
    openedFor_ = nullptr;
}

bool TowerActionsMenuView::isOpen() const noexcept { return isOpen_; }

EngineTowerSpot *TowerActionsMenuView::getOpenedFor() const noexcept {
    return openedFor_;
}

TowerAction TowerActionsMenuView::handleInput() const {
    if (!isOpen_ || !IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return TowerAction::None;

    const Vector2 mouse = GetMousePosition();
    if (canUpgrade_ && CheckCollisionPointRec(mouse, upgradeButton()))
        return TowerAction::Upgrade;
    if (canSell_ && CheckCollisionPointRec(mouse, sellButton()))
        return TowerAction::Sell;
    if (!CheckCollisionPointRec(mouse, frame()))
        return TowerAction::Close;

    return TowerAction::None;
}

void TowerActionsMenuView::draw() const {
    if (!isOpen_)
        return;

    DrawRectangleRec(frame(), RAYWHITE);
    DrawRectangleLinesEx(frame(), 1.0f, DARKGRAY);

    if (canUpgrade_)
        drawButton(upgradeButton(), canSell_ ? "Upgrade" : "Build");

    if (canSell_)
        drawButton(sellButton(), "Sell");
}

// private
void TowerActionsMenuView::drawButton(Rectangle rect, const char *text) {
    const bool hovered = CheckCollisionPointRec(GetMousePosition(), rect);

    DrawRectangleRec(rect, hovered ? SKYBLUE : LIGHTGRAY);
    DrawRectangleLinesEx(rect, 1.0f, DARKGRAY);
    DrawText(text, static_cast<int>(rect.x + padding),
             static_cast<int>(rect.y + (rect.height - fontSize) / 2), fontSize,
             BLACK);
}

Rectangle TowerActionsMenuView::upgradeButton() const noexcept {
    const Rectangle bounds = frame();
    return {bounds.x + padding, bounds.y + padding, buttonWidth, buttonHeight};
}

Rectangle TowerActionsMenuView::sellButton() const noexcept {
    Rectangle rect = upgradeButton();
    if (canUpgrade_)
        rect.y += buttonHeight + padding;

    return rect;
}

Rectangle TowerActionsMenuView::frame() const noexcept {
    const int buttons =
        static_cast<int>(canSell_) + static_cast<int>(canUpgrade_);
    const float width = buttonWidth + 2 * padding;
    const float height = buttons * buttonHeight + (buttons + 1) * padding;

    const float x = static_cast<float>(openedFor_->getX()) + 25.0f;
    const float y = static_cast<float>(openedFor_->getY());

    return {std::clamp(x, 0.0f, std::max(0.0f, gameWidth - width)),
            std::clamp(y, 0.0f, std::max(0.0f, gameHeight - height)), width,
            height};
}
} // namespace engine