#include "engine/test_level.h"

namespace engine {
Texture LoadTestTowerTexture() {
  Image image = GenImageColor(32, 32, BLANK);
  ImageDrawRectangle(&image, 8, 10, 16, 22, BLUE);
  ImageDrawRectangle(&image, 5, 4, 22, 8, DARKBLUE);
  ImageDrawRectangle(&image, 5, 0, 5, 4, DARKBLUE);
  ImageDrawRectangle(&image, 14, 0, 4, 4, DARKBLUE);
  ImageDrawRectangle(&image, 22, 0, 5, 4, DARKBLUE);
  ImageDrawRectangle(&image, 13, 22, 6, 10, DARKBLUE);

  Texture texture{LoadTextureFromImage(image)};
  UnloadImage(image);
  return texture;
}

void LoadTestLevel(EngineState &state) {
  GameState &gameState = state.getGameState();
  gameState = GameState(100, 20);

  gameState.addTowerSpot({1, 150.0, 150.0});
  gameState.addTowerSpot({2, 300.0, 300.0});
  gameState.addTowerSpot({3, 450.0, 150.0});
}
}
