#include "engine/game_engine.h"

#include <algorithm>
#include <exception>
#include <filesystem>
#include <optional>

#include "engine/damage_type.h"
#include "engine/game_size.h"
#include "engine/project_loader.h"
#include "engine/test_level.h"
#include "engine/texture.h"
#include "raylib.h"
#include "renderer/renderer.h"

namespace engine {
constexpr const char *windowTitle = "Tower Defence Engine";
constexpr int windowWidth = 1280;
constexpr int windowHeight = 720;
constexpr int targetFps = 60;

int GameEngine::run(const char *projectPath) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(windowWidth, windowHeight, windowTitle);
    if (!IsWindowReady())
        return 1;

    SetTargetFPS(targetFps);
    SetWindowMinSize(800, 450);

    const auto target = LoadRenderTexture(gameWidth, gameHeight);
    if (!IsRenderTextureValid(target)) {
        CloseWindow();
        return 1;
    }

    SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);

    std::optional<ProjectLoader> project;
    static Texture texture;

    GameState &game = state_.getGameState();

    try {
        if (projectPath) {
            auto folder = std::filesystem::absolute(projectPath);

            if (folder.filename() == "project.tdg")
                folder = folder.parent_path();

            const auto &firstWave = project.emplace().load(folder, game);
            waves_.setFirstWave(firstWave);
        } else {
            texture = LoadTestTowerTexture();

            LoadTestLevel(state_, &texture);
            waves_.setFirstWave(GetFirstTestWave());
        }
    } catch (const std::exception &error) {
        TraceLog(LOG_ERROR, "%s", error.what());

        project.reset();
        UnloadRenderTexture(target);
        CloseWindow();

        return 1;
    }

    abilityPanel_.setAbilities(game, controller_);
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
        const int width = GetScreenWidth();
        const int height = GetScreenHeight();

        const float scale = std::min(static_cast<float>(width) / gameWidth,
                                     static_cast<float>(height) / gameHeight);

        if (scale <= 0.0f) {
            BeginDrawing();
            EndDrawing();
            continue;
        }

        const int offsetX = static_cast<int>((width - gameWidth * scale) / 2);
        const int offsetY = static_cast<int>((height - gameHeight * scale) / 2);

        SetMouseOffset(-offsetX, -offsetY);
        SetMouseScale(1.0f / scale, 1.0f / scale);

        handleInput();

        const float speed =
            static_cast<float>(state_.getGameState().getGameSpeedMultiplier());
        update(GetFrameTime() * speed);

        draw(target);

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawTexturePro(target.texture, {0, 0, gameWidth, -gameHeight},
                       {static_cast<float>(offsetX),
                        static_cast<float>(offsetY), gameWidth * scale,
                        gameHeight * scale},
                       {0, 0}, 0.0f, WHITE);
        EndDrawing();
    }

    actionsMenu_.close();
    upgradeMenu_.close();
    mapView_.cancelTargeting();
    towerViews_.clear();

    UnloadRenderTexture(target);
    project.reset();

    if (texture.image.id != 0) {
        UnloadTexture(texture.image);
        texture = {};
    }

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

    if (abilityPanel_.handleInput() || mapView_.handleInput())
        return;

    for (const auto &view : towerViews_) {
        if (view.handleInput())
            break;
    }
}

void GameEngine::update(float deltaTime) {
    auto &game = state_.getGameState();
    if (game.getBaseHP() <= 0 || waves_.finished()) {
        mapView_.cancelTargeting();
        refreshHud();
        return;
    }

    while (deltaTime > 0 && game.getBaseHP() > 0) {
        const float step = std::min(deltaTime, 1.0f / 60);

        game.updateAbilityCooldowns(step);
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

    if (!waves_.isWaveActive() || game.getBaseHP() <= 0)
        mapView_.cancelTargeting();

    refreshHud();
    abilityPanel_.update();

    for (auto &view : towerViews_)
        view.refresh();
}

void GameEngine::draw(RenderTexture2D target) const {
    const auto &game = state_.getGameState();
    const auto *wave = game.getCurrentWave();

    if (!wave)
        wave = waves_.nextWave();

    renderer::RenderData scene;

    scene.paths.reserve(wave->paths.size());
    scene.enemies.reserve(game.getEnemies().size());
    scene.towers.reserve(towerViews_.size());
    scene.projectiles.reserve(game.getProjectiles().size());

    for (const auto &lane : wave->paths) {
        if (lane.path)
            scene.paths.emplace_back(lane.path->waypoints);
    }

    for (const auto &enemy : game.getEnemies()) {
        const auto *texture = enemy.getType().texture;

        scene.enemies.push_back({enemy.state.x, enemy.state.y,
                                 texture ? texture->image : Texture2D{}});
    }

    for (const auto &view : towerViews_)
        scene.towers.push_back(view.renderData());

    for (const auto &projectile : game.getProjectiles()) {
        const auto *type = projectile->damageType;
        const auto *texture = type ? type->texture : nullptr;

        scene.projectiles.push_back({projectile->x, projectile->y,
                                     texture ? texture->image : Texture2D{}});
    }

    renderer::Renderer::drawScene(scene, target);

    BeginTextureMode(target);

    hud_.draw();
    controlPanel_.draw();
    abilityPanel_.displayAbilities();
    mapView_.drawTargeting();
    actionsMenu_.draw();
    upgradeMenu_.draw();

    if (game.getBaseHP() <= 0 || waves_.finished()) {
        const char *message = game.getBaseHP() <= 0 ? "Game Over" : "You Win";

        DrawRectangle(0, 0, gameWidth, gameHeight, Fade(BLACK, 0.7f));
        DrawText(message, (gameWidth - MeasureText(message, 40)) / 2,
                 gameHeight / 2 - 20, 40, RAYWHITE);
    }

    EndTextureMode();
}

void GameEngine::refreshHud() {
    const engine::GameState &gameState = state_.getGameState();
    hud_.updateMoney(gameState.getMoney());
    hud_.updateBaseHP(gameState.getBaseHP());
    hud_.updateWave(gameState.getWaveNumber());
}
} // namespace engine
