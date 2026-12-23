#include "renderer/renderer.h"

#include <algorithm>

namespace renderer {
static bool tryDrawSprite(Vector2 pos, Texture2D texture, float size) {
    if (!IsTextureValid(texture))
        return false;

    const float w = static_cast<float>(texture.width);
    const float h = static_cast<float>(texture.height);

    const float scale = size / std::max(w, h);

    const Rectangle dest{pos.x, pos.y, w * scale, h * scale};

    DrawTexturePro(texture, {0, 0, w, h}, dest,
                   {dest.width / 2, dest.height / 2}, 0.0f, WHITE);

    return true;
}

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
    if (!tryDrawSprite(pos, texture, 48.0f)) {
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

    for (const auto &[x, y, texture] : scene.enemies) {
        const Vector2 pos{static_cast<float>(x), static_cast<float>(y)};

        if (!tryDrawSprite(pos, texture, 32.0f))
            drawEnemy(x, y);
    }

    for (const auto &tower : scene.towers) {
        if (tower.occupied)
            drawTower(tower.position, tower.texture);
        else if (!tryDrawSprite(tower.position, tower.texture, 2 * spotRadius))
            drawTowerSpot(tower.position);
    }

    for (const auto &[x, y, texture] : scene.projectiles) {
        const Vector2 pos{static_cast<float>(x), static_cast<float>(y)};

        if (!tryDrawSprite(pos, texture, 14.0f))
            drawProjectile(x, y);
    }

    EndTextureMode();
}
} // namespace renderer