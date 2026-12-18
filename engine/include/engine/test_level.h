#pragma once

#include "engine/enemy_wave.h"
#include "engine/engine_state.h"
#include "engine/texture.h"

namespace engine {
Texture LoadTestTowerTexture();
const EnemyWave &GetFirstTestWave();
void LoadTestLevel(EngineState &state, const Texture *texture = nullptr);
} // namespace engine
