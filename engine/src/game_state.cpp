#include "engine/game_state.h"

#include <algorithm>
#include <stdexcept>
#include <string>
#include <utility>

#include "libgamerepo/entity/subtype/ability.h"

namespace engine {
GameState::GameState(int32_t money, int32_t baseHP,
                     std::vector<EngineAbility> abilities)
    : money_(money), baseHP_(baseHP), abilities_(std::move(abilities)) {}

int32_t GameState::getMoney() const noexcept { return money_; }
void GameState::setMoney(int32_t money) noexcept { money_ = money; }

int32_t GameState::getBaseHP() const noexcept { return baseHP_; }
void GameState::setBaseHP(int32_t baseHP) noexcept { baseHP_ = baseHP; }

uint16_t GameState::getWaveNumber() const noexcept { return waveNumber_; }
void GameState::setWaveNumber(uint16_t waveNumber) noexcept {
    waveNumber_ = waveNumber;
}

const EnemyWave *GameState::getCurrentWave() const noexcept {
    return currentWave_;
}

void GameState::setCurrentWave(const EnemyWave *wave) noexcept {
    currentWave_ = wave;
}

std::vector<Enemy> &GameState::getEnemies() noexcept { return enemies_; }

const std::vector<Enemy> &GameState::getEnemies() const noexcept {
    return enemies_;
}

std::vector<std::unique_ptr<Projectile>> &GameState::getProjectiles() noexcept {
    return projectiles_;
}

const std::vector<std::unique_ptr<Projectile>> &
GameState::getProjectiles() const noexcept {
    return projectiles_;
}

std::span<EngineAbility> GameState::getAbilities() noexcept {
    return abilities_;
}

EngineAbility *GameState::findAbility(uint32_t abilityId) noexcept {
    const auto ability = std::ranges::find(abilities_, abilityId, [](const auto &entry) {
        return entry.getType().getMetadata().getId();
    });
    return ability == abilities_.end() ? nullptr : &*ability;
}

EngineAbility &GameState::getAbility(uint32_t abilityId) {
    if (auto *ability = findAbility(abilityId))
        return *ability;

    throw std::out_of_range("Ability " + std::to_string(abilityId) +
                            " does not exist.");
}

void GameState::updateAbilityCooldowns(double deltaTime) noexcept {
    for (auto &ability : abilities_)
        ability.updateCooldown(deltaTime);
}

double GameState::getGameSpeedMultiplier() const noexcept {
    return gameSpeedMultiplier_;
}
void GameState::setGameSpeedMultiplier(double multiplier) {
    if (!(multiplier > 0.0))
        throw std::invalid_argument("Game speed multiplier must be >0.0");

    gameSpeedMultiplier_ = multiplier;
}

const std::vector<EngineTowerSpot> &GameState::getTowerSpots() const noexcept {
    return towerSpots_;
}

void GameState::addTowerSpot(const EngineTowerSpot &spot) {
    const auto sameId = [&spot](const EngineTowerSpot &other) {
        return other.getId() == spot.getId();
    };

    if (std::any_of(towerSpots_.begin(), towerSpots_.end(), sameId))
        throw std::invalid_argument(
            "Tower spot " + std::to_string(spot.getId()) + " already exists.");

    towerSpots_.push_back(spot);
}

EngineTowerSpot &GameState::getTowerSpot(uint32_t spotId) {
    const auto it = std::find_if(towerSpots_.begin(), towerSpots_.end(),
                                 [spotId](const EngineTowerSpot &spot) {
                                     return spot.getId() == spotId;
                                 });

    if (it == towerSpots_.end())
        throw std::out_of_range("Tower spot " + std::to_string(spotId) +
                                " does not exist.");

    return *it;
}

const EngineTowerSpot &GameState::getTowerSpot(uint32_t spotId) const {
    const auto it = std::find_if(towerSpots_.begin(), towerSpots_.end(),
                                 [spotId](const EngineTowerSpot &spot) {
                                     return spot.getId() == spotId;
                                 });

    if (it == towerSpots_.end())
        throw std::out_of_range("Tower spot " + std::to_string(spotId) +
                                " does not exist.");

    return *it;
}
} // namespace engine
