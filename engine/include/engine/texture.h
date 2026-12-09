#pragma once

#include "raylib.h"

namespace engine {
struct Texture {
  // The owner releases this GPU texture with UnloadTexture.
  Texture2D image{};
};
} // namespace engine
