#include "renderer/renderer.h"

namespace renderer {
void Renderer::drawPath(const Path &points) {
    for (std::size_t i = 1; i < points.size(); i++) {
        const auto [x, y] = points[i - 1];
        const auto [tx, ty] = points[i];

        DrawLineEx({static_cast<float>(x), static_cast<float>(y)},
                   {static_cast<float>(tx), static_cast<float>(ty)}, 10.0f,
                   LIGHTGRAY);
    }
}

void Renderer::drawBase(double x, double y) {
    DrawRectangle(static_cast<int>(x) - 15, static_cast<int>(y) - 15, 30, 30,
                  DARKBLUE);
}

void Renderer::drawEnemy(double x, double y) {
    DrawCircle(static_cast<int>(x), static_cast<int>(y), 10.0f, RED);
}

void Renderer::drawProjectile(double x, double y) {
    DrawCircle(static_cast<int>(x), static_cast<int>(y), 5.0f, ORANGE);
}

void Renderer::drawTowerSpot(Vector2 pos) {
    DrawCircleV(pos, spotRadius, LIGHTGRAY);
    DrawCircleLinesV(pos, spotRadius, DARKGRAY);
}

void Renderer::drawTower(Vector2 pos, Texture2D texture) {
    if (texture.id != 0) {
        const Vector2 texturePosition{pos.x - texture.width / 2.0f,
                                      pos.y - texture.height / 2.0f};

        DrawTextureV(texture, texturePosition, WHITE);
    } else {
        DrawCircleV(pos, 12.0f, BLUE);

        DrawRectangleRec({pos.x - 3.0f, pos.y - spotRadius, 6.0f, spotRadius},
                         DARKBLUE);
    }
}

void Renderer::drawScene(const RenderData &scene, RenderTexture2D target) {
    BeginTextureMode(target);
    ClearBackground(RAYWHITE);

    for (const Path &points : scene.paths) {
        if (points.empty())
            continue;

        drawPath(points);

        const auto [x, y] = points.back();
        drawBase(x, y);
    }

    for (const auto &[x, y] : scene.enemies)
        drawEnemy(x, y);

    for (const auto &tower : scene.towers) {
        if (tower.occupied)
            drawTower(tower.position, tower.texture);
        else
            drawTowerSpot(tower.position);
    }

    for (const auto &[x, y] : scene.projectiles)
        drawProjectile(x, y);

    EndTextureMode();
}
} // namespace renderer