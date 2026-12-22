#include "engine/game_control_panel.h"

#include <utility>

#include "engine/game_size.h"
#include "raylib.h"

namespace engine {
namespace {
constexpr float buttonWidth = 110.0f;
constexpr float buttonHeight = 30.0f;
constexpr float padding = 10.0f;
constexpr int fontSize = 18;

Rectangle buttonRect(int index) {
    return {gameWidth - (2 - index) * (buttonWidth + padding), padding,
            buttonWidth, buttonHeight};
}

void drawButton(int index, const char *text, bool enabled) {
    const Rectangle rect = buttonRect(index);
    const bool hovered =
        enabled && CheckCollisionPointRec(GetMousePosition(), rect);
    DrawRectangleRec(rect, hovered ? SKYBLUE : LIGHTGRAY);
    DrawRectangleLinesEx(rect, 1.0f, DARKGRAY);
    DrawText(text, static_cast<int>(rect.x + padding),
             static_cast<int>(rect.y + (buttonHeight - fontSize) / 2), fontSize,
             enabled ? BLACK : GRAY);
}
} // namespace

GameControlPanel::GameControlPanel(std::function<void(double)> changeGameSpeed,
                                   std::function<void()> startNextWave)
    : changeGameSpeed_(std::move(changeGameSpeed)),
      startNextWave_(std::move(startNextWave)) {}

void GameControlPanel::enableNextWaveButton() noexcept {
    nextWaveButtonEnabled_ = true;
}

void GameControlPanel::disableNextWaveButton() noexcept {
    nextWaveButtonEnabled_ = false;
}

void GameControlPanel::selectNextWaveHandler() const {
    if (nextWaveButtonEnabled_ && startNextWave_)
        startNextWave_();
}

void GameControlPanel::setGameSpeed(double multiplier) const {
    changeGameSpeed_(multiplier);
}

void GameControlPanel::updateSpeedDisplay(double multiplier) noexcept {
    selectedSpeed_ = multiplier;
}

bool GameControlPanel::handleInput() const {
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return false;

    const Vector2 mouse = GetMousePosition();
    if (CheckCollisionPointRec(mouse, buttonRect(0))) {
        selectNextWaveHandler();
        return true;
    }

    if (CheckCollisionPointRec(mouse, buttonRect(1))) {
        setGameSpeed(selectedSpeed_ < 3.0 ? selectedSpeed_ + 1.0 : 1.0);
        return true;
    }

    return false;
}

void GameControlPanel::draw() const {
    drawButton(0, "Next wave", nextWaveButtonEnabled_);
    drawButton(1, TextFormat("%.0fx", selectedSpeed_), true);
}
} // namespace engine
