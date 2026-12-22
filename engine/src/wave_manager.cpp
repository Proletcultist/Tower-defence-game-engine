#include "engine/wave_manager.h"

namespace engine {
bool WaveManager::isWaveActive() const {
    const auto *wave = game_.getCurrentWave();
    return wave && (elapsed_ < wave->duration || !game_.getEnemies().empty());
}

bool WaveManager::canStart() const {
    return next_ && game_.getBaseHP() > 0 && game_.getEnemies().empty() &&
           !isWaveActive();
}

bool WaveManager::finished() const {
    return game_.getCurrentWave() && !next_ && !isWaveActive();
}

void WaveManager::startNextWave() {
    if (!canStart())
        return;

    game_.setCurrentWave(next_);
    next_ = next_->nextWave;

    game_.setWaveNumber(game_.getWaveNumber() + 1);

    elapsed_ = 0.0;
    nextSecond_ = 0;

    updateSpawns(0.0);
}

void WaveManager::updateSpawns(double deltaTime) {
    const auto *wave = game_.getCurrentWave();

    if (!wave || game_.getBaseHP() <= 0)
        return;

    elapsed_ += deltaTime;

    while (nextSecond_ < wave->duration && nextSecond_ <= elapsed_) {
        for (std::size_t i = 0; i < wave->paths.size(); i++) {
            const auto &lane = wave->paths[i];

            if (!lane.path || lane.path->waypoints.empty() ||
                lane.enemyTypes.empty() || !lane.spawnRate ||
                nextSecond_ % lane.spawnRate != 0)
                continue;

            const auto index =
                (nextSecond_ / lane.spawnRate) % lane.enemyTypes.size();
            const auto *type = lane.enemyTypes[index];

            if (!type)
                continue;

            auto &enemy = game_.getEnemies().emplace_back(
                Enemy::createEnemy(*type, *lane.path));

            enemy.id = nextId_++;
            enemy.pathIndex = static_cast<int>(i);
        }

        nextSecond_++;
    }
}
} // namespace engine
