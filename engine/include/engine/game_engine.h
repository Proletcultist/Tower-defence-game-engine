#pragma once

#include "engine/engine_state.h"
#include "engine/game_hud.h"

namespace engine {
class GameEngine {
public:
  int run();

private:
  void update(float deltaTime);
  void draw() const;
  void refreshHud();

  EngineState state_;
  GameHUD hud_;
};
} // namespace engine