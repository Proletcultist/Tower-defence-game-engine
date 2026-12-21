#pragma once

#include <utility>
#include <vector>

#include "engine/engine_ability.h"
#include "raylib.h"

namespace engine {
class GameState;
class PlayerInputController;

class AbilityButtonView {
  public:
    AbilityButtonView(EngineAbility &ability, PlayerInputController &controller)
        : ability_(ability), controller_(controller) {}

    EngineAbility &getAbility() const noexcept { return ability_; }
    void useAbility();
    void update() noexcept;
    void targetSelected(std::pair<double, double> position);
    void draw(Rectangle bounds, bool selected) const;

  private:
    EngineAbility &ability_;
    PlayerInputController &controller_;
    double displayedCooldown_ = 0.0;
};

class GameMapView {
  public:
    void requestTarget(AbilityButtonView &requestingButton) noexcept;
    void selectTarget(std::pair<double, double> position);
    void cancelTargeting() noexcept;
    bool isTargeting(const AbilityButtonView &button) const noexcept;
    bool handleInput();
    void drawTargeting() const;

  private:
    bool targetingMode_ = false;
    AbilityButtonView *requestingButton_ = nullptr;
};

class AbilityPanel {
  public:
    explicit AbilityPanel(const GameMapView &mapView) : mapView_(mapView) {}

    void setAbilities(GameState &game, PlayerInputController &controller);
    AbilityButtonView *getButton(const EngineAbility &ability);
    bool handleInput();
    void update() noexcept;
    void displayAbilities() const;

  private:
    const GameMapView &mapView_;
    bool isVisible_ = false;
    std::vector<AbilityButtonView> abilityButtons_;
};
}
