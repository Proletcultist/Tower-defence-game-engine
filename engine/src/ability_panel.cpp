#include "engine/ability_panel.h"

#include <algorithm>
#include <cmath>

#include "engine/game_size.h"
#include "engine/player_input_controller.h"
#include "libgamerepo/entity/subtype/ability.h"

namespace engine {
namespace {
constexpr float margin = 10.0f;
constexpr float buttonWidth = 116.0f;
constexpr float buttonHeight = 34.0f;

Rectangle buttonBounds(std::size_t distanceFromRight) {
    return {gameWidth - distanceFromRight * (buttonWidth + margin),
            gameHeight - buttonHeight - margin, buttonWidth, buttonHeight};
}

Rectangle mapBounds() {
    constexpr float hudHeight = 80.0f;
    constexpr float footerHeight = buttonHeight + 2 * margin;
    return {0.0f, hudHeight, static_cast<float>(gameWidth),
            gameHeight - hudHeight - footerHeight};
}
} // namespace

void AbilityButtonView::useAbility() { controller_.triggerAbility(ability_); }

void AbilityButtonView::update() noexcept {
    displayedCooldown_ = ability_.getCooldownTimer();
}

void AbilityButtonView::targetSelected(std::pair<double, double> position) {
    controller_.targetSelected(*this, position);
}

void AbilityButtonView::draw(Rectangle bounds, bool selected) const {
    const auto &metadata = ability_.getType().getMetadata();
    const bool ready = controller_.checkAbility(metadata.getId());
    const bool hovered =
        ready && CheckCollisionPointRec(GetMousePosition(), bounds);
    const bool healing =
        metadata.getType() == libgamerepo::entity::EntityType::HealingAbility;
    const int x = static_cast<int>(bounds.x);
    const int y = static_cast<int>(bounds.y);

    DrawRectangleRec(bounds, selected || hovered ? SKYBLUE : LIGHTGRAY);
    DrawRectangleLinesEx(bounds, selected ? 2.0f : 1.0f, DARKGRAY);

    if (healing) {
        const Color color = ready ? DARKGREEN : GRAY;
        DrawRectangle(x + 9, y + 15, 16, 4, color);
        DrawRectangle(x + 15, y + 9, 4, 16, color);
    } else {
        const Color color = ready ? MAROON : GRAY;
        DrawCircle(x + 17, y + 17, 7.0f, color);
        DrawCircle(x + 17, y + 17, 3.0f, RAYWHITE);
    }

    const char *label = metadata.getName().c_str();
    if (displayedCooldown_ > 0.0)
        label = TextFormat("%s %.0fs", label, std::ceil(displayedCooldown_));
    DrawText(label, x + 31, y + 9, 16, ready ? BLACK : DARKGRAY);
}

void AbilityPanel::setAbilities(GameState &game,
                                PlayerInputController &controller) {
    abilityButtons_.clear();
    const auto abilities = game.getAbilities();
    abilityButtons_.reserve(abilities.size());
    for (auto &ability : abilities)
        abilityButtons_.emplace_back(ability, controller).update();
    isVisible_ = !abilityButtons_.empty();
}

AbilityButtonView *AbilityPanel::getButton(const EngineAbility &ability) {
    const auto button =
        std::find_if(abilityButtons_.begin(), abilityButtons_.end(),
                     [&ability](const auto &view) {
                         return &view.getAbility() == &ability;
                     });
    return button == abilityButtons_.end() ? nullptr : &*button;
}

bool AbilityPanel::handleInput() {
    if (!isVisible_ || !IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return false;

    const Vector2 mouse = GetMousePosition();
    for (std::size_t i = 0; i < abilityButtons_.size(); ++i) {
        const auto bounds = buttonBounds(abilityButtons_.size() - i);
        if (CheckCollisionPointRec(mouse, bounds)) {
            abilityButtons_[i].useAbility();
            return true;
        }
    }
    return false;
}

void AbilityPanel::update() noexcept {
    for (auto &button : abilityButtons_)
        button.update();
}

void AbilityPanel::displayAbilities() const {
    if (!isVisible_)
        return;

    for (std::size_t i = 0; i < abilityButtons_.size(); ++i) {
        const auto &button = abilityButtons_[i];
        button.draw(buttonBounds(abilityButtons_.size() - i),
                    mapView_.isTargeting(button));
    }
}

void GameMapView::requestTarget(AbilityButtonView &requestingButton) noexcept {
    requestingButton_ = &requestingButton;
    targetingMode_ = true;
}

void GameMapView::selectTarget(std::pair<double, double> position) {
    if (!targetingMode_)
        return;

    auto &button = *requestingButton_;
    cancelTargeting();
    button.targetSelected(position);
}

void GameMapView::cancelTargeting() noexcept {
    targetingMode_ = false;
    requestingButton_ = nullptr;
}

bool GameMapView::isTargeting(const AbilityButtonView &button) const noexcept {
    return requestingButton_ == &button;
}

bool GameMapView::handleInput() {
    if (!targetingMode_)
        return false;

    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
        cancelTargeting();
    else if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        const Vector2 mouse = GetMousePosition();
        if (CheckCollisionPointRec(mouse, mapBounds()))
            selectTarget({mouse.x, mouse.y});
    }
    return true;
}

void GameMapView::drawTargeting() const {
    if (!targetingMode_)
        return;

    const Vector2 mouse = GetMousePosition();
    if (CheckCollisionPointRec(mouse, mapBounds())) {
        DrawCircleLinesV(mouse, EngineAbility::damageTargetRadius, MAROON);
        DrawCircleV(mouse, 2.0f, MAROON);
    }
    DrawText("Select a target  |  Right-click to cancel", 10, gameHeight - 34,
             16, DARKGRAY);
}
} // namespace engine
