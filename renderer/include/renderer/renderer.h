#pragma once

#include <functional>
#include <utility>
#include <vector>

#include "raylib.h"

namespace renderer {
using Point = std::pair<double, double>;
using Path = std::vector<Point>;

struct TowerData {
    Vector2 position{};
    bool occupied = false;
    Texture2D texture{};
};

struct RenderData {
    std::vector<std::reference_wrapper<const Path>> paths;
    std::vector<Point> enemies;
    std::vector<TowerData> towers;
    std::vector<Point> projectiles;
};

class Renderer {
  public:
    static constexpr float spotRadius = 20.0f;

    static void drawScene(const RenderData &scene);

  private:
    static void drawPath(const std::vector<std::pair<double, double>> &points);
    static void drawBase(double x, double y);
    static void drawEnemy(double x, double y);
    static void drawProjectile(double x, double y);
    static void drawTowerSpot(Vector2 pos);
    static void drawTower(Vector2 pos, Texture2D texture = {});
};
} // namespace renderer