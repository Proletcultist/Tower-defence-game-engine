#include "engine/tower_upgrade_menu.h"

#include <algorithm>
#include <utility>

#include "engine/game_size.h"

namespace engine {
constexpr float buttonWidth = 180.0f;
constexpr float buttonHeight = 30.0f;
constexpr float padding = 6.0f;
constexpr int fontSize = 18;

void TowerUpgradeMenu::showUpgrades(
    EngineTowerSpot &towerSpot, std::vector<TowerOption> availableOptions,
    std::vector<TowerOption> unavailableOptions) {
    openedFor_ = &towerSpot;
    availableOptions_ = std::move(availableOptions);
    unavailableOptions_ = std::move(unavailableOptions);
    isOpen_ = true;
}

void TowerUpgradeMenu::close() noexcept {
    isOpen_ = false;
    openedFor_ = nullptr;
}

bool TowerUpgradeMenu::isOpen() const noexcept { return isOpen_; }

EngineTowerSpot *TowerUpgradeMenu::getOpenedFor() const noexcept {
    return openedFor_;
}

std::optional<TowerOption>
TowerUpgradeMenu::handleInput(bool &closeRequested) const {
    closeRequested = false;
    if (!isOpen_ || !IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return std::nullopt;

    const Vector2 mouse = GetMousePosition();
    for (std::size_t i = 0; i < availableOptions_.size(); i++) {
        if (CheckCollisionPointRec(mouse, optionButton(i)))
            return availableOptions_[i];
    }

    closeRequested = !CheckCollisionPointRec(mouse, frame());
    return std::nullopt;
}

void TowerUpgradeMenu::draw() const {
    if (!isOpen_)
        return;

    const Rectangle bounds = frame();
    DrawRectangleRec(bounds, RAYWHITE);
    DrawRectangleLinesEx(bounds, 1.0f, DARKGRAY);

    const std::size_t count =
        availableOptions_.size() + unavailableOptions_.size();
    if (count == 0) {
        DrawText("No upgrades", static_cast<int>(bounds.x + 2 * padding),
                 static_cast<int>(bounds.y + 2 * padding), fontSize, GRAY);
        return;
    }

    const Vector2 mouse = GetMousePosition();
    for (std::size_t i = 0; i < count; i++) {
        const bool available = i < availableOptions_.size();
        const TowerOption &option =
            available ? availableOptions_[i]
                      : unavailableOptions_[i - availableOptions_.size()];

        const Rectangle rect = optionButton(i);
        const bool hovered = CheckCollisionPointRec(mouse, rect);
        Color background = LIGHTGRAY;

        if (!available)
            background = Fade(LIGHTGRAY, 0.5f);
        else if (hovered)
            background = SKYBLUE;

        DrawRectangleRec(rect, background);
        DrawRectangleLinesEx(rect, 1.0f, DARKGRAY);
        DrawText(TextFormat("Tower %zu - %u", i + 1, option.first),
                 static_cast<int>(rect.x + padding),
                 static_cast<int>(rect.y + (rect.height - fontSize) / 2),
                 fontSize, available ? BLACK : GRAY);
    }
}

// private
Rectangle TowerUpgradeMenu::optionButton(std::size_t index) const noexcept {
    const Rectangle bounds = frame();
    return {bounds.x + padding,
            bounds.y + padding + index * (buttonHeight + padding), buttonWidth,
            buttonHeight};
}

Rectangle TowerUpgradeMenu::frame() const noexcept {
    const std::size_t total =
        availableOptions_.size() + unavailableOptions_.size();
    const float rows = static_cast<float>(std::max<std::size_t>(1, total));
    const float width = buttonWidth + 2 * padding;
    const float height = rows * buttonHeight + (rows + 1) * padding;

    const float x = static_cast<float>(openedFor_->getX()) + 25.0f;
    const float y = static_cast<float>(openedFor_->getY());

    return {std::clamp(x, 0.0f, std::max(0.0f, gameWidth - width)),
            std::clamp(y, 0.0f, std::max(0.0f, gameHeight - height)), width,
            height};
}
} // namespace engine