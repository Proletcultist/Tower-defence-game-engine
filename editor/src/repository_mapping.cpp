#include "editor/repository_mapping.h"
#include "editor/entity.h"
#include "editor/entity_properties.h"
#include "editor/hierarchy_view_model.h"
#include "libgamerepo/entity/entity.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/subtypes.h"
#include "libgamerepo/entity/type.h"
#include "libgamerepo/repository/repository.h"

#include <algorithm>
#include <iterator>
#include <memory>
#include <variant>

static entity::Entity repoEntityToEditorEntity(
    const std::unique_ptr<libgamerepo::entity::Entity> &raw_ent) {
    switch (raw_ent->getMetadata().getType()) {
    case libgamerepo::entity::EntityType::PoisoningEffect: {
        libgamerepo::entity::subtype::PoisoningEffect *ent =
            static_cast<libgamerepo::entity::subtype::PoisoningEffect *>(
                raw_ent.get());

        return entity::Entity{
            ent->getMetadata().getId(),
            entity::EntityType::Effect,
            ent->getMetadata().getName(),
            entity::PoisoningEffectProperties{
                ent->getRange(),
                ent->getDuration(),
                ent->getRate(),
                ent->getDamage(),
                ent->getPoisoningDuration(),
                ent->getPoisoningRate(),
            },
        };
    }
    case libgamerepo::entity::EntityType::GameLevel: {
        libgamerepo::entity::subtype::GameLevel *ent =
            static_cast<libgamerepo::entity::subtype::GameLevel *>(
                raw_ent.get());

        std::optional<entity::EntityId> gameMap =
            ent->getGameMap().transform([](auto rel) { return rel.getId(); });

        std::vector<entity::EntityId> abilities;
        std::transform(ent->getAbilities().begin(), ent->getAbilities().end(),
                       std::back_inserter(abilities),
                       [](auto rel) { return rel.getId(); });

        std::vector<entity::EntityId> waves;
        std::transform(ent->getEnemyWaves().begin(), ent->getEnemyWaves().end(),
                       std::back_inserter(waves),
                       [](auto rel) { return rel.getId(); });

        return entity::Entity{
            ent->getMetadata().getId(),
            entity::EntityType::Level,
            ent->getMetadata().getName(),
            entity::LevelProperties{
                ent->getInitialPlayerMoney(),
                ent->getInitialPlayerHPs(),
                gameMap,
                abilities,
                waves,
            },
        };
    }
    case libgamerepo::entity::EntityType::DamageAbility: {
        libgamerepo::entity::subtype::DamageAbility *ent =
            static_cast<libgamerepo::entity::subtype::DamageAbility *>(
                raw_ent.get());

        return entity::Entity{
            ent->getMetadata().getId(),
            entity::EntityType::Ability,
            ent->getMetadata().getName(),
            entity::AbilityProperties(entity::DamageAbilityProperties{
                ent->getDamageType().transform(
                    [](auto rel) { return rel.getId(); }),
            }),
        };
    }
    case libgamerepo::entity::EntityType::DamageEffect: {
        libgamerepo::entity::subtype::DamageEffect *ent =
            static_cast<libgamerepo::entity::subtype::DamageEffect *>(
                raw_ent.get());

        return entity::Entity{
            ent->getMetadata().getId(),
            entity::EntityType::Effect,
            ent->getMetadata().getName(),
            entity::DamageEffectProperties{
                ent->getRange(),
                ent->getDuration(),
                ent->getRate(),
                ent->getDamage(),
            },
        };
    }
    case libgamerepo::entity::EntityType::DamageType: {
        libgamerepo::entity::subtype::DamageType *ent =
            static_cast<libgamerepo::entity::subtype::DamageType *>(
                raw_ent.get());

        std::optional<entity::EntityId> texture =
            ent->getTexture().transform([](auto rel) { return rel.getId(); });

        std::vector<entity::EntityId> effects;
        std::transform(ent->getEffects().begin(), ent->getEffects().end(),
                       std::back_inserter(effects),
                       [](auto rel) { return rel.getId(); });

        entity::DamageKind kind = entity::DamageKind::Projectile;
        switch (ent->getKind()) {
        case libgamerepo::entity::subtype::DamageKind::projectile:
            kind = entity::DamageKind::Projectile;
            break;
        case libgamerepo::entity::subtype::DamageKind::instantReach:
            kind = entity::DamageKind::InstantReach;
            break;
        case libgamerepo::entity::subtype::DamageKind::homingProjectile:
            kind = entity::DamageKind::HomingProjectile;
            break;
        }

        return entity::Entity{
            ent->getMetadata().getId(),
            entity::EntityType::DamageType,
            ent->getMetadata().getName(),
            entity::DamageTypeProperties{
                texture,
                effects,
                kind,
            },
        };
    }
    case libgamerepo::entity::EntityType::EnemyPath: {
        libgamerepo::entity::subtype::EnemyPath *ent =
            static_cast<libgamerepo::entity::subtype::EnemyPath *>(
                raw_ent.get());

        return entity::Entity{
            ent->getMetadata().getId(),
            entity::EntityType::EnemyPath,
            ent->getMetadata().getName(),
            entity::EnemyPathProperties{
                ent->getWaypoints(),
            },
        };
    }
    case libgamerepo::entity::EntityType::EnemyType: {
        libgamerepo::entity::subtype::EnemyType *ent =
            static_cast<libgamerepo::entity::subtype::EnemyType *>(
                raw_ent.get());

        std::optional<entity::EntityId> texture =
            ent->getTexture().transform([](auto rel) { return rel.getId(); });

        std::map<entity::EntityId, double> effectMultipliers;
        for (const auto &kv : ent->getEffectMultipliers()) {
            effectMultipliers.emplace(kv.first.getId(), kv.second);
        }

        return entity::Entity{
            ent->getMetadata().getId(),
            entity::EntityType::EnemyType,
            ent->getMetadata().getName(),
            entity::EnemyTypeProperties{
                texture,
                ent->getSpeed(),
                ent->getHP(),
                ent->getReward(),
                effectMultipliers,
            },
        };
    }
    case libgamerepo::entity::EntityType::EnemyWave: {
        libgamerepo::entity::subtype::EnemyWave *ent =
            static_cast<libgamerepo::entity::subtype::EnemyWave *>(
                raw_ent.get());

        std::vector<entity::EntityId> paths;
        std::transform(ent->getPaths().begin(), ent->getPaths().end(),
                       std::back_inserter(paths),
                       [](auto rel) { return rel.getId(); });

        return entity::Entity{
            ent->getMetadata().getId(),
            entity::EntityType::EnemyWave,
            ent->getMetadata().getName(),
            entity::EnemyWaveProperties{
                paths,
                ent->getDuration(),
            },
        };
    }
    case libgamerepo::entity::EntityType::EnemyWaveOnPath: {
        libgamerepo::entity::subtype::EnemyWaveOnPath *ent =
            static_cast<libgamerepo::entity::subtype::EnemyWaveOnPath *>(
                raw_ent.get());

        std::optional<entity::EntityId> path =
            ent->getPath().transform([](auto rel) { return rel.getId(); });

        std::vector<entity::EntityId> enemyTypes;
        std::transform(ent->getEnemyTypes().begin(), ent->getEnemyTypes().end(),
                       std::back_inserter(enemyTypes),
                       [](auto rel) { return rel.getId(); });

        return entity::Entity{
            ent->getMetadata().getId(),
            entity::EntityType::EnemyWaveOnPath,
            ent->getMetadata().getName(),
            entity::EnemyWaveOnPathProperties{
                path,
                enemyTypes,
                ent->getSpawnRate(),
            },
        };
    }
    case libgamerepo::entity::EntityType::GameMap: {
        libgamerepo::entity::subtype::GameMap *ent =
            static_cast<libgamerepo::entity::subtype::GameMap *>(raw_ent.get());

        std::optional<entity::EntityId> background =
            ent->getGameMapBackground().transform(
                [](auto rel) { return rel.getId(); });

        std::vector<entity::EntityId> spots;
        std::transform(ent->getSpots().begin(), ent->getSpots().end(),
                       std::back_inserter(spots),
                       [](auto rel) { return rel.getId(); });

        std::vector<entity::EntityId> paths;
        std::transform(ent->getPaths().begin(), ent->getPaths().end(),
                       std::back_inserter(paths),
                       [](auto rel) { return rel.getId(); });

        return entity::Entity{
            ent->getMetadata().getId(),
            entity::EntityType::GameMap,
            ent->getMetadata().getName(),
            entity::GameMapProperties{
                background,
                spots,
                paths,
            },
        };
    }
    case libgamerepo::entity::EntityType::GameMapBackground: {
        libgamerepo::entity::subtype::GameMapBackground *ent =
            static_cast<libgamerepo::entity::subtype::GameMapBackground *>(
                raw_ent.get());

        std::vector<std::vector<std::optional<entity::EntityId>>> tiles;
        std::transform(
            ent->getTiles().begin(), ent->getTiles().end(),
            std::back_inserter(tiles), [](const auto &innerVec) {
                std::vector<std::optional<entity::EntityId>> innerResult;

                std::transform(innerVec.begin(), innerVec.end(),
                               std::back_inserter(innerResult),
                               [](auto maybe_rel) {
                                   return maybe_rel.transform(
                                       [](auto rel) { return rel.getId(); });
                               });

                return innerResult;
            });

        return entity::Entity{
            ent->getMetadata().getId(),
            entity::EntityType::GameMapBackground,
            ent->getMetadata().getName(),
            entity::GameMapBackgroundProperties{
                ent->getCellSize(),
                ent->getHeight(),
                ent->getWidth(),
                tiles,
            },
        };
    }
    case libgamerepo::entity::EntityType::HealingAbility: {
        libgamerepo::entity::subtype::HealingAbility *ent =
            static_cast<libgamerepo::entity::subtype::HealingAbility *>(
                raw_ent.get());

        return entity::Entity{
            ent->getMetadata().getId(),
            entity::EntityType::Ability,
            ent->getMetadata().getName(),
            entity::AbilityProperties(entity::HealingAbilityProperties{
                ent->getHP(),
            }),
        };
    }
    case libgamerepo::entity::EntityType::SlownessEffect: {
        libgamerepo::entity::subtype::SlownessEffect *ent =
            static_cast<libgamerepo::entity::subtype::SlownessEffect *>(
                raw_ent.get());

        return entity::Entity{
            ent->getMetadata().getId(),
            entity::EntityType::Effect,
            ent->getMetadata().getName(),
            entity::SlownessEffectProperties{
                ent->getRange(),
                ent->getDuration(),
                ent->getRate(),
                ent->getMultiplier(),
                ent->getSlownessDuration(),
            },
        };
    }
    case libgamerepo::entity::EntityType::Texture: {
        libgamerepo::entity::subtype::Texture *ent =
            static_cast<libgamerepo::entity::subtype::Texture *>(raw_ent.get());

        std::optional<entity::ImageData> image =
            ent->getImage().transform([](auto img) {
                return entity::ImageData{
                    img.extension,
                    img.bytes,
                };
            });

        return entity::Entity{
            ent->getMetadata().getId(),
            entity::EntityType::Texture,
            ent->getMetadata().getName(),
            entity::TextureProperties{
                image,
            },
        };
    }
    case libgamerepo::entity::EntityType::TowerSpot: {
        libgamerepo::entity::subtype::TowerSpot *ent =
            static_cast<libgamerepo::entity::subtype::TowerSpot *>(
                raw_ent.get());

        std::optional<entity::EntityId> texture =
            ent->getTexture().transform([](auto rel) { return rel.getId(); });

        std::vector<std::pair<uint32_t, entity::EntityId>> buildableTowers;
        std::transform(
            ent->getBuildableTowers().begin(), ent->getBuildableTowers().end(),
            std::back_inserter(buildableTowers),
            [](auto cost_rel) -> std::pair<uint32_t, entity::EntityId> {
                return {cost_rel.first, cost_rel.second.getId()};
            });

        return entity::Entity{
            ent->getMetadata().getId(),
            entity::EntityType::TowerSpot,
            ent->getMetadata().getName(),
            entity::TowerSpotProperties{
                ent->getX(),
                ent->getY(),
                texture,
                buildableTowers,
            },
        };
    }
    case libgamerepo::entity::EntityType::TowerType: {
        libgamerepo::entity::subtype::TowerType *ent =
            static_cast<libgamerepo::entity::subtype::TowerType *>(
                raw_ent.get());

        std::optional<entity::EntityId> texture =
            ent->getTexture().transform([](auto rel) { return rel.getId(); });

        std::optional<entity::EntityId> damageType =
            ent->getDamageType().transform(
                [](auto rel) { return rel.getId(); });

        std::vector<std::pair<uint32_t, entity::EntityId>> promotions;
        std::transform(
            ent->getPromotions().begin(), ent->getPromotions().end(),
            std::back_inserter(promotions),
            [](auto cost_rel) -> std::pair<uint32_t, entity::EntityId> {
                return {cost_rel.first, cost_rel.second.getId()};
            });

        return entity::Entity{
            ent->getMetadata().getId(),
            entity::EntityType::TowerType,
            ent->getMetadata().getName(),
            entity::TowerTypeProperties{
                texture,
                damageType,
                ent->getAttachRange(),
                ent->getCooldown(),
                ent->getSellPrice(),
                promotions,
            },
        };
    }
    }
}

static std::optional<std::unique_ptr<libgamerepo::entity::Entity>>
editorEntityToRepoEntity(const entity::Entity &raw_ent) {
    switch (raw_ent.type) {
    case entity::EntityType::None: {
        return std::nullopt;
    }
    case entity::EntityType::Level: {
        entity::LevelProperties props =
            std::get<entity::LevelProperties>(raw_ent.properties);

        std::optional<libgamerepo::entity::IncludeEntityRelationship<
            libgamerepo::entity::subtype::GameMap>>
            gameMap = props.gameMap.transform([](uint32_t id) {
                return libgamerepo::entity::IncludeEntityRelationship<
                    libgamerepo::entity::subtype::GameMap>(id);
            });

        std::vector<libgamerepo::entity::IncludeEntityRelationship<
            libgamerepo::entity::subtype::Ability>>
            abilities;
        std::transform(
            props.abilities.begin(), props.abilities.end(),
            std::back_inserter(abilities), [](uint32_t id) {
                return libgamerepo::entity::IncludeEntityRelationship<
                    libgamerepo::entity::subtype::Ability>(id);
            });

        std::vector<libgamerepo::entity::IncludeEntityRelationship<
            libgamerepo::entity::subtype::EnemyWave>>
            waves;
        std::transform(
            props.waves.begin(), props.waves.end(), std::back_inserter(waves),
            [](uint32_t id) {
                return libgamerepo::entity::IncludeEntityRelationship<
                    libgamerepo::entity::subtype::EnemyWave>(id);
            });

        return std::make_unique<libgamerepo::entity::subtype::GameLevel>(
            libgamerepo::entity::subtype::GameLevel(raw_ent.id, raw_ent.name,
                                                    props.initialPlayerMoney,
                                                    props.initialPlayerHPs,
                                                    gameMap, abilities, waves));
    }
    case entity::EntityType::GameMapBackground: {
        entity::GameMapBackgroundProperties props =
            std::get<entity::GameMapBackgroundProperties>(raw_ent.properties);

        std::vector<std::vector<
            std::optional<libgamerepo::entity::IncludeEntityRelationship<
                libgamerepo::entity::subtype::Texture>>>>
            tiles;
        std::transform(
            props.tiles.begin(), props.tiles.end(), std::back_inserter(tiles),
            [](const auto &innerVec) {
                std::vector<std::optional<
                    libgamerepo::entity::IncludeEntityRelationship<
                        libgamerepo::entity::subtype::Texture>>>
                    innerResult;

                std::transform(
                    innerVec.begin(), innerVec.end(),
                    std::back_inserter(innerResult), [](auto maybe_id) {
                        return maybe_id.transform([](uint32_t id) {
                            return libgamerepo::entity::
                                IncludeEntityRelationship<
                                    libgamerepo::entity::subtype::Texture>(id);
                        });
                    });

                return innerResult;
            });

        return std::make_unique<
            libgamerepo::entity::subtype::GameMapBackground>(
            libgamerepo::entity::subtype::GameMapBackground(
                raw_ent.id, raw_ent.name, props.cellSize, props.height,
                props.width, tiles));
    }
    case entity::EntityType::GameMap: {
        entity::GameMapProperties props =
            std::get<entity::GameMapProperties>(raw_ent.properties);

        std::optional<libgamerepo::entity::IncludeEntityRelationship<
            libgamerepo::entity::subtype::GameMapBackground>>
            background = props.background.transform([](uint32_t id) {
                return libgamerepo::entity::IncludeEntityRelationship<
                    libgamerepo::entity::subtype::GameMapBackground>(id);
            });

        std::vector<libgamerepo::entity::IncludeEntityRelationship<
            libgamerepo::entity::subtype::TowerSpot>>
            spots;
        std::transform(
            props.spots.begin(), props.spots.end(), std::back_inserter(spots),
            [](uint32_t id) {
                return libgamerepo::entity::IncludeEntityRelationship<
                    libgamerepo::entity::subtype::TowerSpot>(id);
            });

        std::vector<libgamerepo::entity::IncludeEntityRelationship<
            libgamerepo::entity::subtype::EnemyPath>>
            paths;
        std::transform(
            props.paths.begin(), props.paths.end(), std::back_inserter(paths),
            [](uint32_t id) {
                return libgamerepo::entity::IncludeEntityRelationship<
                    libgamerepo::entity::subtype::EnemyPath>(id);
            });

        return std::make_unique<libgamerepo::entity::subtype::GameMap>(
            libgamerepo::entity::subtype::GameMap(raw_ent.id, raw_ent.name,
                                                  background, spots, paths));
    }
    case entity::EntityType::Texture: {
        entity::TextureProperties props =
            std::get<entity::TextureProperties>(raw_ent.properties);

        std::optional<libgamerepo::entity::subtype::ImageData> image =
            props.image.transform([](auto img) {
                return libgamerepo::entity::subtype::ImageData{
                    img.extension,
                    img.bytes,
                };
            });

        return std::make_unique<libgamerepo::entity::subtype::Texture>(
            libgamerepo::entity::subtype::Texture(raw_ent.id, raw_ent.name,
                                                  image));
    }
    case entity::EntityType::EnemyType: {
        entity::EnemyTypeProperties props =
            std::get<entity::EnemyTypeProperties>(raw_ent.properties);

        std::optional<libgamerepo::entity::IncludeEntityRelationship<
            libgamerepo::entity::subtype::Texture>>
            texture = props.texture.transform([](uint32_t id) {
                return libgamerepo::entity::IncludeEntityRelationship<
                    libgamerepo::entity::subtype::Texture>(id);
            });

        std::map<libgamerepo::entity::IncludeEntityRelationship<
                     libgamerepo::entity::subtype::Effect>,
                 double>
            effectMultipliers;
        for (const auto &kv : props.effectMultipliers) {
            effectMultipliers.emplace(
                libgamerepo::entity::IncludeEntityRelationship<
                    libgamerepo::entity::subtype::Effect>(kv.first),
                kv.second);
        }

        return std::make_unique<libgamerepo::entity::subtype::EnemyType>(
            libgamerepo::entity::subtype::EnemyType(
                raw_ent.id, raw_ent.name, texture, props.speed, props.hitPoints,
                props.reward, effectMultipliers));
    }
    case entity::EntityType::EnemyWave: {
        entity::EnemyWaveProperties props =
            std::get<entity::EnemyWaveProperties>(raw_ent.properties);

        std::vector<libgamerepo::entity::IncludeEntityRelationship<
            libgamerepo::entity::subtype::EnemyWaveOnPath>>
            paths;
        std::transform(
            props.paths.begin(), props.paths.end(), std::back_inserter(paths),
            [](uint32_t id) {
                return libgamerepo::entity::IncludeEntityRelationship<
                    libgamerepo::entity::subtype::EnemyWaveOnPath>(id);
            });

        return std::make_unique<libgamerepo::entity::subtype::EnemyWave>(
            libgamerepo::entity::subtype::EnemyWave(raw_ent.id, raw_ent.name,
                                                    paths, props.duration));
    }
    case entity::EntityType::EnemyWaveOnPath: {
        entity::EnemyWaveOnPathProperties props =
            std::get<entity::EnemyWaveOnPathProperties>(raw_ent.properties);

        std::optional<libgamerepo::entity::ReferenceEntityRelationship<
            libgamerepo::entity::subtype::EnemyPath>>
            path = props.path.transform([](uint32_t id) {
                return libgamerepo::entity::ReferenceEntityRelationship<
                    libgamerepo::entity::subtype::EnemyPath>(id);
            });

        std::vector<libgamerepo::entity::IncludeEntityRelationship<
            libgamerepo::entity::subtype::EnemyType>>
            enemyTypes;
        std::transform(
            props.enemyTypes.begin(), props.enemyTypes.end(),
            std::back_inserter(enemyTypes), [](uint32_t id) {
                return libgamerepo::entity::IncludeEntityRelationship<
                    libgamerepo::entity::subtype::EnemyType>(id);
            });

        return std::make_unique<libgamerepo::entity::subtype::EnemyWaveOnPath>(
            libgamerepo::entity::subtype::EnemyWaveOnPath(
                raw_ent.id, raw_ent.name, path, enemyTypes, props.spawnRate));
    }
    case entity::EntityType::EnemyPath: {
        entity::EnemyPathProperties props =
            std::get<entity::EnemyPathProperties>(raw_ent.properties);

        return std::make_unique<libgamerepo::entity::subtype::EnemyPath>(
            libgamerepo::entity::subtype::EnemyPath(raw_ent.id, raw_ent.name,
                                                    props.waypoints));
    }
    case entity::EntityType::TowerType: {
        entity::TowerTypeProperties props =
            std::get<entity::TowerTypeProperties>(raw_ent.properties);

        std::optional<libgamerepo::entity::IncludeEntityRelationship<
            libgamerepo::entity::subtype::Texture>>
            texture = props.texture.transform([](uint32_t id) {
                return libgamerepo::entity::IncludeEntityRelationship<
                    libgamerepo::entity::subtype::Texture>(id);
            });

        std::optional<libgamerepo::entity::IncludeEntityRelationship<
            libgamerepo::entity::subtype::DamageType>>
            damageType = props.damageType.transform([](uint32_t id) {
                return libgamerepo::entity::IncludeEntityRelationship<
                    libgamerepo::entity::subtype::DamageType>(id);
            });

        std::vector<
            std::pair<uint32_t, libgamerepo::entity::IncludeEntityRelationship<
                                    libgamerepo::entity::subtype::TowerType>>>
            promotions;
        std::transform(
            props.promotions.begin(), props.promotions.end(),
            std::back_inserter(promotions),
            [](auto cost_rel)
                -> std::pair<uint32_t,
                             libgamerepo::entity::IncludeEntityRelationship<
                                 libgamerepo::entity::subtype::TowerType>> {
                return {cost_rel.first,
                        libgamerepo::entity::IncludeEntityRelationship<
                            libgamerepo::entity::subtype::TowerType>(
                            cost_rel.second)};
            });

        return std::make_unique<libgamerepo::entity::subtype::TowerType>(
            libgamerepo::entity::subtype::TowerType(
                raw_ent.id, raw_ent.name, texture, damageType,
                props.attackRange, props.cooldown, props.sellPrice,
                promotions));
    }
    case entity::EntityType::TowerSpot: {
        entity::TowerSpotProperties props =
            std::get<entity::TowerSpotProperties>(raw_ent.properties);

        std::optional<libgamerepo::entity::IncludeEntityRelationship<
            libgamerepo::entity::subtype::Texture>>
            texture = props.texture.transform([](uint32_t id) {
                return libgamerepo::entity::IncludeEntityRelationship<
                    libgamerepo::entity::subtype::Texture>(id);
            });

        std::vector<
            std::pair<uint32_t, libgamerepo::entity::IncludeEntityRelationship<
                                    libgamerepo::entity::subtype::TowerType>>>
            buildableTowers;
        std::transform(
            props.buildableTowers.begin(), props.buildableTowers.end(),
            std::back_inserter(buildableTowers),
            [](auto cost_rel)
                -> std::pair<uint32_t,
                             libgamerepo::entity::IncludeEntityRelationship<
                                 libgamerepo::entity::subtype::TowerType>> {
                return {cost_rel.first,
                        libgamerepo::entity::IncludeEntityRelationship<
                            libgamerepo::entity::subtype::TowerType>(
                            cost_rel.second)};
            });

        return std::make_unique<libgamerepo::entity::subtype::TowerSpot>(
            libgamerepo::entity::subtype::TowerSpot(raw_ent.id, raw_ent.name,
                                                    props.x, props.y, texture,
                                                    buildableTowers));
    }
    case entity::EntityType::DamageType: {
        entity::DamageTypeProperties props =
            std::get<entity::DamageTypeProperties>(raw_ent.properties);

        std::optional<libgamerepo::entity::IncludeEntityRelationship<
            libgamerepo::entity::subtype::Texture>>
            texture = props.texture.transform([](uint32_t id) {
                return libgamerepo::entity::IncludeEntityRelationship<
                    libgamerepo::entity::subtype::Texture>(id);
            });

        std::vector<libgamerepo::entity::IncludeEntityRelationship<
            libgamerepo::entity::subtype::Effect>>
            effects;
        std::transform(
            props.effects.begin(), props.effects.end(),
            std::back_inserter(effects), [](uint32_t id) {
                return libgamerepo::entity::IncludeEntityRelationship<
                    libgamerepo::entity::subtype::Effect>(id);
            });

        libgamerepo::entity::subtype::DamageKind kind =
            libgamerepo::entity::subtype::DamageKind::projectile;
        switch (props.kind) {
        case entity::DamageKind::Projectile:
            kind = libgamerepo::entity::subtype::DamageKind::projectile;
            break;
        case entity::DamageKind::InstantReach:
            kind = libgamerepo::entity::subtype::DamageKind::instantReach;
            break;
        case entity::DamageKind::HomingProjectile:
            kind = libgamerepo::entity::subtype::DamageKind::homingProjectile;
            break;
        }

        return std::make_unique<libgamerepo::entity::subtype::DamageType>(
            libgamerepo::entity::subtype::DamageType(raw_ent.id, raw_ent.name,
                                                     texture, effects, kind));
    }
    case entity::EntityType::Ability: {
        entity::AbilityProperties props =
            std::get<entity::AbilityProperties>(raw_ent.properties);

        return std::visit(
            [&raw_ent](
                auto value) -> std::unique_ptr<libgamerepo::entity::Entity> {
                using T = std::decay_t<decltype(value)>;

                if constexpr (std::is_same_v<
                                  T, entity::HealingAbilityProperties>) {
                    return std::make_unique<
                        libgamerepo::entity::subtype::HealingAbility>(
                        libgamerepo::entity::subtype::HealingAbility(
                            raw_ent.id, raw_ent.name, value.hitPoints));
                } else if constexpr (std::is_same_v<
                                         T, entity::DamageAbilityProperties>) {
                    std::optional<
                        libgamerepo::entity::IncludeEntityRelationship<
                            libgamerepo::entity::subtype::DamageType>>
                        damageType = value.damageType.transform([](uint32_t
                                                                       id) {
                            return libgamerepo::entity::
                                IncludeEntityRelationship<
                                    libgamerepo::entity::subtype::DamageType>(
                                    id);
                        });

                    return std::make_unique<
                        libgamerepo::entity::subtype::DamageAbility>(
                        libgamerepo::entity::subtype::DamageAbility(
                            raw_ent.id, raw_ent.name, damageType));
                } else {
                    throw std::invalid_argument(
                        "Unknown ability properties type");
                }
            },
            props.ability);
    }
    case entity::EntityType::Effect: {
        entity::EffectProperties props =
            std::get<entity::EffectProperties>(raw_ent.properties);

        return std::visit(
            [&raw_ent](
                auto value) -> std::unique_ptr<libgamerepo::entity::Entity> {
                using T = std::decay_t<decltype(value)>;

                if constexpr (std::is_same_v<
                                  T, entity::PoisoningEffectProperties>) {
                    return std::make_unique<
                        libgamerepo::entity::subtype::PoisoningEffect>(
                        libgamerepo::entity::subtype::PoisoningEffect(
                            raw_ent.id, raw_ent.name, value.range,
                            value.duration, value.rate, value.damage,
                            value.poisoningDuration, value.poisoningRate));
                } else if constexpr (std::is_same_v<
                                         T, entity::DamageEffectProperties>) {
                    return std::make_unique<
                        libgamerepo::entity::subtype::DamageEffect>(
                        libgamerepo::entity::subtype::DamageEffect(
                            raw_ent.id, raw_ent.name, value.range,
                            value.duration, value.rate, value.damage));
                } else if constexpr (std::is_same_v<
                                         T, entity::SlownessEffectProperties>) {
                    return std::make_unique<
                        libgamerepo::entity::subtype::SlownessEffect>(
                        libgamerepo::entity::subtype::SlownessEffect(
                            raw_ent.id, raw_ent.name, value.range,
                            value.duration, value.rate, value.multiplier,
                            value.slownessDuration));
                } else {
                    throw std::invalid_argument(
                        "Unknown effect properties type");
                }
            },
            props);
    }
    }
}

hierarchy::HierarchyViewModel repository_mapping::repoToHierarchy(
    const libgamerepo::repository::GameRepository &repo) {
    std::vector<entity::Entity> entities;

    for (const auto &[_, ent] : repo.getEntities()) {
        entities.push_back(repoEntityToEditorEntity(ent));
    }

    return hierarchy::HierarchyViewModel(std::move(entities), repo.getNextId());
}

libgamerepo::repository::GameRepository
repository_mapping::hierarchyToRepo(const hierarchy::HierarchyViewModel &hier) {
    std::map<uint32_t, std::unique_ptr<libgamerepo::entity::Entity>> entities;

    for (const auto &[_, ents] : hier.getProjectEntities()) {
        for (const entity::Entity &ent : ents) {
            std::optional<std::unique_ptr<libgamerepo::entity::Entity>>
                mapped_ent = editorEntityToRepoEntity(ent);
            if (mapped_ent) {
                entities.emplace(ent.id, std::move(*mapped_ent));
            }
        }
    }

    return libgamerepo::repository::GameRepository(std::move(entities),
                                                   hier.getNextId());
}
