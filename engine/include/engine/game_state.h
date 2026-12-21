#pragma once

#include <cstdint>
#include <memory>
#include <span>
#include <vector>

#include "engine/enemy.h"
#include "engine/enemy_wave.h"
#include "engine/engine_ability.h"
#include "engine/engine_tower_spot.h"
#include "engine/projectile.h"

namespace engine {
class GameState {
  public:
    GameState() = default;
    GameState(int32_t money, int32_t baseHP,
              std::vector<EngineAbility> abilities = {});

    int32_t getMoney() const noexcept;
    void setMoney(int32_t money) noexcept;

    int32_t getBaseHP() const noexcept;
    void setBaseHP(int32_t baseHP) noexcept;

    uint16_t getWaveNumber() const noexcept;
    void setWaveNumber(uint16_t waveNumber) noexcept;

    const EnemyWave *getCurrentWave() const noexcept;
    void setCurrentWave(const EnemyWave *wave) noexcept;

    std::vector<Enemy> &getEnemies() noexcept;
    const std::vector<Enemy> &getEnemies() const noexcept;

    std::vector<std::unique_ptr<Projectile>> &getProjectiles() noexcept;
    const std::vector<std::unique_ptr<Projectile>> &
    getProjectiles() const noexcept;

    std::span<EngineAbility> getAbilities() noexcept;
    EngineAbility *findAbility(uint32_t abilityId) noexcept;
    EngineAbility &getAbility(uint32_t abilityId);
    void updateAbilityCooldowns(double deltaTime) noexcept;

    double getGameSpeedMultiplier() const noexcept;
    void setGameSpeedMultiplier(double multiplier);

    const std::vector<EngineTowerSpot> &getTowerSpots() const noexcept;
    void addTowerSpot(const EngineTowerSpot &spot);
    EngineTowerSpot &getTowerSpot(uint32_t spotId);
    const EngineTowerSpot &getTowerSpot(uint32_t spotId) const;

  private:
    int32_t money_ = 0;
    int32_t baseHP_ = 0;
    uint16_t waveNumber_ = 0;
    const EnemyWave *currentWave_ = nullptr;
    std::vector<Enemy> enemies_;
    std::vector<std::unique_ptr<Projectile>> projectiles_;
    std::vector<EngineAbility> abilities_;
    double gameSpeedMultiplier_ = 1.0;
    std::vector<EngineTowerSpot> towerSpots_;
};
} // namespace engine
