#include "engine/game_engine.h"

#include <algorithm>

#include "engine/test_level.h"
#include "raylib.h"
#include "renderer/renderer.h"

namespace engine {
constexpr const char *windowTitle = "Tower Defence Engine";
constexpr int windowWidth = 800;
constexpr int windowHeight = 450;
constexpr int targetFps = 60;

int GameEngine::run() {
    InitWindow(windowWidth, windowHeight, windowTitle);
    if (!IsWindowReady())
        return 1;

    SetTargetFPS(targetFps);

    static Texture texture;
    texture = LoadTestTowerTexture();

    LoadTestLevel(state_, &texture);
    GameState &game = state_.getGameState();
    controlPanel_.updateSpeedDisplay(game.getGameSpeedMultiplier());

    towerViews_.reserve(game.getTowerSpots().size());

    for (const auto &spot : game.getTowerSpots()) {
        towerViews_.emplace_back(
            game.getTowerSpot(spot.getId()), [this](EngineTowerSpot &selected) {
                controller_.openActionsMenuForTower(selected);
            });
    }

    controlPanel_.enableNextWaveButton();
    refreshHud();

    while (!WindowShouldClose()) {
        handleInput();

        const float speed =
            static_cast<float>(state_.getGameState().getGameSpeedMultiplier());
        update(GetFrameTime() * speed);

        BeginDrawing();
        ClearBackground(RAYWHITE);
        draw();
        EndDrawing();
    }

    actionsMenu_.close();
    upgradeMenu_.close();
    towerViews_.clear();

    UnloadTexture(texture.image);
    texture = {};

    CloseWindow();
    return 0;
}

void GameEngine::handleInput() {
    if (state_.getGameState().getBaseHP() <= 0 || waves_.finished())
        return;

    if (upgradeMenu_.isOpen()) {
        bool close = false;
        const auto option = upgradeMenu_.handleInput(close);

        if (option) {
            auto &spot = *upgradeMenu_.getOpenedFor();
            const auto &[price, type] = *option;

            if (const auto *current = spot.getTowerType())
                controller_.upgradeTower(spot, *current, *type);
            else
                controller_.placeTower(spot, *type, price);
        }

        if (close || option)
            upgradeMenu_.close();

        return;
    }

    if (actionsMenu_.isOpen()) {
        const auto action = actionsMenu_.handleInput();

        if (action == TowerAction::None)
            return;

        auto &spot = *actionsMenu_.getOpenedFor();
        actionsMenu_.close();

        if (action == TowerAction::Upgrade)
            controller_.openUpgradeMenuForTower(spot);
        else if (action == TowerAction::Sell)
            controller_.sellTower(spot);

        return;
    }

    if (controlPanel_.handleInput())
        return;

    for (const auto &view : towerViews_) {
        if (view.handleInput())
            break;
    }
}

void GameEngine::update(float deltaTime) {
    if (state_.getGameState().getBaseHP() <= 0 || waves_.finished())
        return;

    while (deltaTime > 0 && state_.getGameState().getBaseHP() > 0) {
        const float step = std::min(deltaTime, 1.0f / 60);

        combat_.processAttacks(step);
        combat_.updateEffects(step);
        movement_.moveEnemies(step);
        movement_.moveProjectiles(step);
        combat_.processProjectilesCollision(step);
        waves_.updateSpawns(step);

        deltaTime -= step;
    }

    if (waves_.canStart())
        controlPanel_.enableNextWaveButton();
    else
        controlPanel_.disableNextWaveButton();

    refreshHud();

    for (auto &view : towerViews_)
        view.refresh();
}

void GameEngine::draw() const {
    const auto &game = state_.getGameState();
    const auto *wave = game.getCurrentWave();

    if (!wave)
        wave = &GetFirstTestWave();

    renderer::RenderData scene;

    scene.paths.reserve(wave->paths.size());
    scene.enemies.reserve(game.getEnemies().size());
    scene.towers.reserve(towerViews_.size());
    scene.projectiles.reserve(game.getProjectiles().size());

    for (const auto &lane : wave->paths) {
        if (lane.path)
            scene.paths.emplace_back(lane.path->waypoints);
    }

    for (const auto &enemy : game.getEnemies())
        scene.enemies.emplace_back(enemy.state.x, enemy.state.y);

    for (const auto &view : towerViews_)
        scene.towers.push_back(view.renderData());

    for (const auto &projectile : game.getProjectiles())
        scene.projectiles.emplace_back(projectile->x, projectile->y);

    renderer::Renderer::drawScene(scene);

    hud_.draw();
    controlPanel_.draw();
    actionsMenu_.draw();
    upgradeMenu_.draw();

    if (game.getBaseHP() <= 0 || waves_.finished()) {
        const char *message = game.getBaseHP() <= 0 ? "Game Over" : "You Win";

        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(),
                      Fade(BLACK, 0.7f));
        DrawText(message, (GetScreenWidth() - MeasureText(message, 40)) / 2,
                 GetScreenHeight() / 2 - 20, 40, RAYWHITE);
    }
}

void GameEngine::refreshHud() {
    const engine::GameState &gameState = state_.getGameState();
    hud_.updateMoney(gameState.getMoney());
    hud_.updateBaseHP(gameState.getBaseHP());
    hud_.updateWave(gameState.getWaveNumber());
}
} // namespace engine
