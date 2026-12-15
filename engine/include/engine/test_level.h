#pragma once

#include "engine/engine_state.h"
#include "engine/texture.h"

namespace engine {
Texture LoadTestTowerTexture();
void LoadTestLevel(EngineState &state, const Texture *texture = nullptr);
} // namespace engine
