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

const EnemyWave &GetFirstTestWave() {
    static const EnemyPath route{{{20, 220},
                                  {350, 220},
                                  {350, 360},
                                  {590, 360},
                                  {590, 175},
                                  {770, 175}}};

    static const EnemyType runner{nullptr, 160.0, 10, 5, {}};

    static const EnemyWaveOnPath lane{&route, {&runner}, 1};

    static const EnemyWave second{{lane}, 3, nullptr};

    static const EnemyWave first{{lane}, 2, &second};

    return first;
}

void LoadTestLevel(EngineState &state, const Texture *texture) {
    static const Damage hit = [] {
        Damage damage;
        damage.damage = 10;
        return damage;
    }();

    static const DamageType attack{nullptr, {&hit}, DamageKind::InstantReach};

    static const DamageType homing{
        nullptr, {&hit}, DamageKind::HomingProjectile};

    static TowerType sniper{nullptr, &homing, 250.0, 3, 90, {}};
    sniper.texture = texture;

    static const TowerType archer{nullptr, &attack, 120.0,
                                  1,       25,      {{120, &sniper}}};

    static const DamageType shell{nullptr, {&hit}, DamageKind::Projectile};

    static const TowerType cannon{nullptr, &shell, 100.0, 2, 40, {}};

    const std::vector<TowerOption> buildable{{50, &archer}, {80, &cannon}};

    GameState &gameState = state.getGameState();
    gameState = GameState(170, 5);

    gameState.addTowerSpot({1, 150.0, 150.0, buildable});
    gameState.addTowerSpot({2, 300.0, 300.0, buildable});
    gameState.addTowerSpot({3, 450.0, 150.0, buildable});
}
} // namespace engine
