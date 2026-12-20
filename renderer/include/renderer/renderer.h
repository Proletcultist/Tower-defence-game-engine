#pragma once

#include <utility>
#include <vector>

#include "raylib.h"

namespace renderer {
class Renderer {
  public:
    static constexpr float spotRadius = 20.0f;

    static void drawPath(const std::vector<std::pair<double, double>> &points);
    static void drawBase(double x, double y);
    static void drawEnemy(double x, double y);
    static void drawProjectile(double x, double y);
    static void drawTowerSpot(Vector2 pos);
    static void drawTower(Vector2 pos, Texture2D texture = {});
    static void drawHud(int money, int hp, unsigned wave);
    static void drawResult(const char *text, int width, int height);
    static void drawPanel(Rectangle rect);
    static void drawButton(Rectangle rect, const char *text, bool enabled,
                           bool hovered, float padding, bool faded = false);
    static void drawEmptyMenu(Rectangle rect);
};
} // namespace renderer