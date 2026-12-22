#include "editor/hierarchy_relationships.h"

#include <algorithm>
#include <type_traits>
#include <variant>

namespace hierarchy::relationships {
namespace {
template <typename T>
bool ContainsId(const std::vector<T> &values, entity::EntityId id) {
    return std::find(values.begin(), values.end(), id) != values.end();
}

template <typename T>
bool EraseId(std::vector<T> &values, entity::EntityId id) {
    const auto oldSize = values.size();

    values.erase(std::remove(values.begin(), values.end(), id), values.end());

    return values.size() != oldSize;
}
} // namespace

std::vector<entity::EntityId>
GetIncludedEntityIds(const entity::EntityProperties &properties) {
    std::vector<entity::EntityId> ids;

    std::visit(
        [&ids](const auto &value) {
            using T = std::decay_t<decltype(value)>;

            if constexpr (std::is_same_v<T, entity::LevelProperties>) {
                if (value.gameMap) {
                    ids.push_back(*value.gameMap);
                }

                ids.insert(ids.end(), value.abilities.begin(),
                           value.abilities.end());
                ids.insert(ids.end(), value.waves.begin(), value.waves.end());
            } else if constexpr (std::is_same_v<
                                     T, entity::GameMapBackgroundProperties>) {
                for (const auto &row : value.tiles) {
                    for (const auto &tile : row) {
                        if (tile) {
                            ids.push_back(*tile);
                        }
                    }
                }
            } else if constexpr (std::is_same_v<T, entity::GameMapProperties>) {
                if (value.background) {
                    ids.push_back(*value.background);
                }

                ids.insert(ids.end(), value.spots.begin(), value.spots.end());
                ids.insert(ids.end(), value.paths.begin(), value.paths.end());
            } else if constexpr (std::is_same_v<T,
                                                entity::EnemyTypeProperties>) {
                if (value.texture) {
                    ids.push_back(*value.texture);
                }

                for (const auto &[effectId, multiplier] :
                     value.effectMultipliers) {
                    (void)multiplier;
                    ids.push_back(effectId);
                }
            } else if constexpr (std::is_same_v<T,
                                                entity::EnemyWaveProperties>) {
                ids.insert(ids.end(), value.paths.begin(), value.paths.end());
            } else if constexpr (std::is_same_v<
                                     T, entity::EnemyWaveOnPathProperties>) {
                ids.insert(ids.end(), value.enemyTypes.begin(),
                           value.enemyTypes.end());
            } else if constexpr (std::is_same_v<T,
                                                entity::TowerTypeProperties>) {
                if (value.texture) {
                    ids.push_back(*value.texture);
                }

                if (value.damageType) {
                    ids.push_back(*value.damageType);
                }

                for (const auto &[requiredLevel, towerId] : value.promotions) {
                    (void)requiredLevel;
                    ids.push_back(towerId);
                }
            } else if constexpr (std::is_same_v<T,
                                                entity::TowerSpotProperties>) {
                if (value.texture) {
                    ids.push_back(*value.texture);
                }

                for (const auto &[price, towerId] : value.buildableTowers) {
                    (void)price;
                    ids.push_back(towerId);
                }
            } else if constexpr (std::is_same_v<T,
                                                entity::DamageTypeProperties>) {
                if (value.texture) {
                    ids.push_back(*value.texture);
                }

                ids.insert(ids.end(), value.effects.begin(),
                           value.effects.end());
            } else if constexpr (std::is_same_v<T, entity::AbilityProperties>) {
                if (const auto *damage =
                        std::get_if<entity::DamageAbilityProperties>(
                            &value.ability)) {
                    if (damage->damageType) {
                        ids.push_back(*damage->damageType);
                    }
                }
            }
        },
        properties);

    return ids;
}

bool CanAddIncludedReference(const entity::Entity &parent,
                             const entity::Entity &child) {
    if (parent.id == child.id || child.type == entity::EntityType::Level) {
        return false;
    }

    return std::visit(
        [&child](const auto &properties) {
            using T = std::decay_t<decltype(properties)>;

            if constexpr (std::is_same_v<T, entity::LevelProperties>) {
                if (child.type == entity::EntityType::GameMap) {
                    return !properties.gameMap;
                }

                if (child.type == entity::EntityType::Ability) {
                    return !ContainsId(properties.abilities, child.id);
                }

                if (child.type == entity::EntityType::EnemyWave) {
                    return !ContainsId(properties.waves, child.id);
                }

                return false;
            } else if constexpr (std::is_same_v<
                                     T, entity::GameMapBackgroundProperties>) {
                return false;
            } else if constexpr (std::is_same_v<T, entity::GameMapProperties>) {
                if (child.type == entity::EntityType::GameMapBackground) {
                    return !properties.background;
                }

                if (child.type == entity::EntityType::TowerSpot) {
                    return !ContainsId(properties.spots, child.id);
                }

                if (child.type == entity::EntityType::EnemyPath) {
                    return !ContainsId(properties.paths, child.id);
                }

                return false;
            } else if constexpr (std::is_same_v<T,
                                                entity::EnemyTypeProperties>) {
                if (child.type == entity::EntityType::Texture) {
                    return !properties.texture;
                }

                if (child.type == entity::EntityType::Effect) {
                    return properties.effectMultipliers.find(child.id) ==
                           properties.effectMultipliers.end();
                }

                return false;
            } else if constexpr (std::is_same_v<T,
                                                entity::EnemyWaveProperties>) {
                return child.type == entity::EntityType::EnemyWaveOnPath &&
                       !ContainsId(properties.paths, child.id);
            } else if constexpr (std::is_same_v<
                                     T, entity::EnemyWaveOnPathProperties>) {
                return child.type == entity::EntityType::EnemyType &&
                       !ContainsId(properties.enemyTypes, child.id);
            } else if constexpr (std::is_same_v<T,
                                                entity::TowerTypeProperties>) {
                if (child.type == entity::EntityType::Texture) {
                    return !properties.texture;
                }

                if (child.type == entity::EntityType::DamageType) {
                    return !properties.damageType;
                }

                if (child.type == entity::EntityType::TowerType) {
                    return std::none_of(properties.promotions.begin(),
                                        properties.promotions.end(),
                                        [&child](const auto &promotion) {
                                            return promotion.second == child.id;
                                        });
                }

                return false;
            } else if constexpr (std::is_same_v<T,
                                                entity::TowerSpotProperties>) {
                if (child.type == entity::EntityType::Texture) {
                    return !properties.texture;
                }

                if (child.type == entity::EntityType::TowerType) {
                    return std::none_of(properties.buildableTowers.begin(),
                                        properties.buildableTowers.end(),
                                        [&child](const auto &tower) {
                                            return tower.second == child.id;
                                        });
                }

                return false;
            } else if constexpr (std::is_same_v<T,
                                                entity::DamageTypeProperties>) {
                if (child.type == entity::EntityType::Texture) {
                    return !properties.texture;
                }

                if (child.type == entity::EntityType::Effect) {
                    return !ContainsId(properties.effects, child.id);
                }

                return false;
            } else if constexpr (std::is_same_v<T, entity::AbilityProperties>) {
                if (child.type != entity::EntityType::DamageType) {
                    return false;
                }

                const auto *damage =
                    std::get_if<entity::DamageAbilityProperties>(
                        &properties.ability);

                return damage != nullptr && !damage->damageType;
            } else {
                return false;
            }
        },
        parent.properties);
}

bool AddIncludedReference(entity::Entity &parent, const entity::Entity &child) {
    if (!CanAddIncludedReference(parent, child)) {
        return false;
    }

    return std::visit(
        [&child](auto &properties) {
            using T = std::decay_t<decltype(properties)>;

            if constexpr (std::is_same_v<T, entity::LevelProperties>) {
                if (child.type == entity::EntityType::GameMap) {
                    properties.gameMap = child.id;
                } else if (child.type == entity::EntityType::Ability) {
                    properties.abilities.push_back(child.id);
                } else if (child.type == entity::EntityType::EnemyWave) {
                    properties.waves.push_back(child.id);
                } else {
                    return false;
                }

                return true;
            } else if constexpr (std::is_same_v<T, entity::GameMapProperties>) {
                if (child.type == entity::EntityType::GameMapBackground) {
                    properties.background = child.id;
                } else if (child.type == entity::EntityType::TowerSpot) {
                    properties.spots.push_back(child.id);
                } else if (child.type == entity::EntityType::EnemyPath) {
                    properties.paths.push_back(child.id);
                } else {
                    return false;
                }

                return true;
            } else if constexpr (std::is_same_v<T,
                                                entity::EnemyTypeProperties>) {
                if (child.type == entity::EntityType::Texture) {
                    properties.texture = child.id;
                } else if (child.type == entity::EntityType::Effect) {
                    properties.effectMultipliers.emplace(child.id, 1.0);
                } else {
                    return false;
                }

                return true;
            } else if constexpr (std::is_same_v<T,
                                                entity::EnemyWaveProperties>) {
                properties.paths.push_back(child.id);
                return true;
            } else if constexpr (std::is_same_v<
                                     T, entity::EnemyWaveOnPathProperties>) {
                properties.enemyTypes.push_back(child.id);
                return true;
            } else if constexpr (std::is_same_v<T,
                                                entity::TowerTypeProperties>) {
                if (child.type == entity::EntityType::Texture) {
                    properties.texture = child.id;
                } else if (child.type == entity::EntityType::DamageType) {
                    properties.damageType = child.id;
                } else if (child.type == entity::EntityType::TowerType) {
                    properties.promotions.emplace_back(0, child.id);
                } else {
                    return false;
                }

                return true;
            } else if constexpr (std::is_same_v<T,
                                                entity::TowerSpotProperties>) {
                if (child.type == entity::EntityType::Texture) {
                    properties.texture = child.id;
                } else if (child.type == entity::EntityType::TowerType) {
                    properties.buildableTowers.emplace_back(0, child.id);
                } else {
                    return false;
                }

                return true;
            } else if constexpr (std::is_same_v<T,
                                                entity::DamageTypeProperties>) {
                if (child.type == entity::EntityType::Texture) {
                    properties.texture = child.id;
                } else if (child.type == entity::EntityType::Effect) {
                    properties.effects.push_back(child.id);
                } else {
                    return false;
                }

                return true;
            } else if constexpr (std::is_same_v<T, entity::AbilityProperties>) {
                if (child.type != entity::EntityType::DamageType) {
                    return false;
                }

                auto *damage = std::get_if<entity::DamageAbilityProperties>(
                    &properties.ability);

                if (damage == nullptr) {
                    return false;
                }

                damage->damageType = child.id;
                return true;
            } else {
                return false;
            }
        },
        parent.properties);
}

bool RemoveIncludedReference(entity::Entity &parent,
                             const entity::Entity &child) {
    return std::visit(
        [&child](auto &properties) {
            using T = std::decay_t<decltype(properties)>;

            if constexpr (std::is_same_v<T, entity::LevelProperties>) {
                if (child.type == entity::EntityType::GameMap &&
                    properties.gameMap == child.id) {
                    properties.gameMap.reset();
                    return true;
                }

                if (child.type == entity::EntityType::Ability) {
                    return EraseId(properties.abilities, child.id);
                }

                if (child.type == entity::EntityType::EnemyWave) {
                    return EraseId(properties.waves, child.id);
                }

                return false;
            } else if constexpr (std::is_same_v<T, entity::GameMapProperties>) {
                if (child.type == entity::EntityType::GameMapBackground &&
                    properties.background == child.id) {
                    properties.background.reset();
                    return true;
                }

                if (child.type == entity::EntityType::TowerSpot) {
                    return EraseId(properties.spots, child.id);
                }

                if (child.type == entity::EntityType::EnemyPath) {
                    return EraseId(properties.paths, child.id);
                }

                return false;
            } else if constexpr (std::is_same_v<
                                     T, entity::GameMapBackgroundProperties>) {
                return false;
            } else if constexpr (std::is_same_v<T,
                                                entity::EnemyTypeProperties>) {
                if (child.type == entity::EntityType::Texture &&
                    properties.texture == child.id) {
                    properties.texture.reset();
                    return true;
                }

                if (child.type == entity::EntityType::Effect) {
                    return properties.effectMultipliers.erase(child.id) != 0;
                }

                return false;
            } else if constexpr (std::is_same_v<T,
                                                entity::EnemyWaveProperties>) {
                return child.type == entity::EntityType::EnemyWaveOnPath &&
                       EraseId(properties.paths, child.id);
            } else if constexpr (std::is_same_v<
                                     T, entity::EnemyWaveOnPathProperties>) {
                return child.type == entity::EntityType::EnemyType &&
                       EraseId(properties.enemyTypes, child.id);
            } else if constexpr (std::is_same_v<T,
                                                entity::TowerTypeProperties>) {
                if (child.type == entity::EntityType::Texture &&
                    properties.texture == child.id) {
                    properties.texture.reset();
                    return true;
                }

                if (child.type == entity::EntityType::DamageType &&
                    properties.damageType == child.id) {
                    properties.damageType.reset();
                    return true;
                }

                if (child.type == entity::EntityType::TowerType) {
                    const auto oldSize = properties.promotions.size();

                    properties.promotions.erase(
                        std::remove_if(properties.promotions.begin(),
                                       properties.promotions.end(),
                                       [&child](const auto &promotion) {
                                           return promotion.second == child.id;
                                       }),
                        properties.promotions.end());

                    return properties.promotions.size() != oldSize;
                }

                return false;
            } else if constexpr (std::is_same_v<T,
                                                entity::TowerSpotProperties>) {
                if (child.type == entity::EntityType::Texture &&
                    properties.texture == child.id) {
                    properties.texture.reset();
                    return true;
                }

                if (child.type == entity::EntityType::TowerType) {
                    const auto oldSize = properties.buildableTowers.size();

                    properties.buildableTowers.erase(
                        std::remove_if(properties.buildableTowers.begin(),
                                       properties.buildableTowers.end(),
                                       [&child](const auto &tower) {
                                           return tower.second == child.id;
                                       }),
                        properties.buildableTowers.end());

                    return properties.buildableTowers.size() != oldSize;
                }

                return false;
            } else if constexpr (std::is_same_v<T,
                                                entity::DamageTypeProperties>) {
                if (child.type == entity::EntityType::Texture &&
                    properties.texture == child.id) {
                    properties.texture.reset();
                    return true;
                }

                if (child.type == entity::EntityType::Effect) {
                    return EraseId(properties.effects, child.id);
                }

                return false;
            } else if constexpr (std::is_same_v<T, entity::AbilityProperties>) {
                if (child.type != entity::EntityType::DamageType) {
                    return false;
                }

                auto *damage = std::get_if<entity::DamageAbilityProperties>(
                    &properties.ability);

                if (damage == nullptr || damage->damageType != child.id) {
                    return false;
                }

                damage->damageType.reset();
                return true;
            } else {
                return false;
            }
        },
        parent.properties);
}
} // namespace hierarchy::relationships