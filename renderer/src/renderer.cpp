#include "renderer/renderer.h"

namespace renderer {
void Renderer::drawPath(const std::vector<std::pair<double, double>> &points) {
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

void Renderer::drawHud(int money, int hp, unsigned wave) {
    DrawText(TextFormat("Money: %d", money), 10, 10, 20, GOLD);
    DrawText(TextFormat("Base HP: %d", hp), 10, 34, 20, MAROON);
    DrawText(TextFormat("Wave: %d", wave), 10, 58, 20, BLUE);
}

void Renderer::drawResult(const char *text, int width, int height) {
    DrawRectangle(0, 0, width, height, Fade(BLACK, 0.7f));
    DrawText(text, (width - MeasureText(text, 40)) / 2, height / 2 - 20, 40,
             RAYWHITE);
}

void Renderer::drawPanel(Rectangle rect) {
    DrawRectangleRec(rect, RAYWHITE);
    DrawRectangleLinesEx(rect, 1.0f, DARKGRAY);
}

void Renderer::drawButton(Rectangle rect, const char *text, bool enabled,
                          bool hovered, float padding, bool faded) {
    Color background = enabled && hovered ? SKYBLUE : LIGHTGRAY;

    if (!enabled && faded)
        background = Fade(background, 0.5f);

    DrawRectangleRec(rect, background);
    DrawRectangleLinesEx(rect, 1.0f, DARKGRAY);

    DrawText(text, static_cast<int>(rect.x + padding),
             static_cast<int>(rect.y + (rect.height - 18) / 2), 18,
             enabled ? BLACK : GRAY);
}

void Renderer::drawEmptyMenu(Rectangle rect) {
    DrawText("No Upgrades", static_cast<int>(rect.x + 12),
             static_cast<int>(rect.y + 12), 18, GRAY);
}
} // namespace renderer