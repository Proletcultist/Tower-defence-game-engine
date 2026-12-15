#include "editor/repository_mapping.h"
#include "editor/hierarchy_view_model.h"
#include "editor/entity.h"
#include "editor/entity_properties.h"
#include "libgamerepo/repository/repository.h"
#include "libgamerepo/entity/entity.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/type.h"
#include "libgamerepo/entity/subtypes.h"

#include <memory>
#include <algorithm>
#include <iterator>

static entity::Entity repoEntityToEditorEntity(const std::unique_ptr<libgamerepo::entity::Entity> &raw_ent) {
    switch (raw_ent->getMetadata().getType()) {
        case libgamerepo::entity::EntityType::PoisoningEffect: {
            libgamerepo::entity::subtype::PoisoningEffect *ent = static_cast<libgamerepo::entity::subtype::PoisoningEffect*>(raw_ent.get());

            return entity::Entity {
               ent->getMetadata().getId(),
               entity::EntityType::Effect,
               ent->getMetadata().getName(),
               entity::PoisoningEffectProperties {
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
            libgamerepo::entity::subtype::GameLevel *ent = static_cast<libgamerepo::entity::subtype::GameLevel*>(raw_ent.get());

            std::optional<entity::EntityId> gameMap = ent->getGameMap()
                       .transform([](auto rel) { return rel.getId(); });

            std::vector<entity::EntityId> abilities;
            std::transform(ent->getAbilities().begin(), ent->getAbilities().end(),
                std::back_inserter(abilities),
                [](auto rel) { return rel.getId(); });

            std::vector<entity::EntityId> waves;
            std::transform(ent->getEnemyWaves().begin(), ent->getEnemyWaves().end(),
                std::back_inserter(waves),
                [](auto rel) { return rel.getId(); });

            return entity::Entity {
               ent->getMetadata().getId(),
               entity::EntityType::Level,
               ent->getMetadata().getName(),
               entity::LevelProperties {
                   ent->getInitialPlayerHPs(),
                   gameMap,
                   abilities,
                   waves,
               },
            };
        }
        case libgamerepo::entity::EntityType::DamageAbility: {
            libgamerepo::entity::subtype::DamageAbility *ent = static_cast<libgamerepo::entity::subtype::DamageAbility*>(raw_ent.get());

            return entity::Entity {
               ent->getMetadata().getId(),
               entity::EntityType::Ability,
               ent->getMetadata().getName(),
               entity::AbilityProperties(entity::DamageAbilityProperties {
                   ent->getDamageType()
                       .transform([](auto rel) { return rel.getId(); }),
               }),
            };
        }
        case libgamerepo::entity::EntityType::DamageEffect: {
            libgamerepo::entity::subtype::DamageEffect *ent = static_cast<libgamerepo::entity::subtype::DamageEffect*>(raw_ent.get());

            return entity::Entity {
               ent->getMetadata().getId(),
               entity::EntityType::Effect,
               ent->getMetadata().getName(),
               entity::DamageEffectProperties {
                   ent->getRange(),
                   ent->getDuration(),
                   ent->getRate(),
                   ent->getDamage(),
               },
            };
        }
        case libgamerepo::entity::EntityType::DamageType: {
            libgamerepo::entity::subtype::DamageType *ent = static_cast<libgamerepo::entity::subtype::DamageType*>(raw_ent.get());

            std::optional<entity::EntityId> texture = ent->getTexture()
                .transform([](auto rel) { return rel.getId(); });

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

            return entity::Entity {
               ent->getMetadata().getId(),
               entity::EntityType::DamageType,
               ent->getMetadata().getName(),
               entity::DamageTypeProperties {
                   texture,
                   effects,
                   kind,
               },
            };
        }
        case libgamerepo::entity::EntityType::EnemyPath: {
            libgamerepo::entity::subtype::EnemyPath *ent = static_cast<libgamerepo::entity::subtype::EnemyPath*>(raw_ent.get());

            return entity::Entity {
               ent->getMetadata().getId(),
               entity::EntityType::EnemyPath,
               ent->getMetadata().getName(),
               entity::EnemyPathProperties {
                   ent->getWaypoints(),
               },
            };
        }
        case libgamerepo::entity::EntityType::EnemyType: {
            libgamerepo::entity::subtype::EnemyType *ent = static_cast<libgamerepo::entity::subtype::EnemyType*>(raw_ent.get());

            std::optional<entity::EntityId> texture = ent->getTexture()
                .transform([](auto rel){ return rel.getId(); });

            std::map<entity::EntityId, double> effectMultipliers;
            for (const auto &kv : ent->getEffectMultipliers()) {
                effectMultipliers.emplace(kv.first.getId(), kv.second);
            }

            return entity::Entity {
               ent->getMetadata().getId(),
               entity::EntityType::EnemyType,
               ent->getMetadata().getName(),
               entity::EnemyTypeProperties {
                    texture,
                    ent->getSpeed(),
                    ent->getHP(),
                    ent->getReward(),
                    effectMultipliers,
               },
            };
        }
        case libgamerepo::entity::EntityType::EnemyWave: {
            libgamerepo::entity::subtype::EnemyWave *ent = static_cast<libgamerepo::entity::subtype::EnemyWave*>(raw_ent.get());

            std::vector<entity::EntityId> paths;
            std::transform(ent->getPaths().begin(), ent->getPaths().end(),
                std::back_inserter(paths),
                [](auto rel) { return rel.getId(); });

            return entity::Entity {
               ent->getMetadata().getId(),
               entity::EntityType::EnemyWave,
               ent->getMetadata().getName(),
               entity::EnemyWaveProperties {
                   paths,
                   ent->getDuration(),
               },
            };
        }
        case libgamerepo::entity::EntityType::EnemyWaveOnPath: {
            libgamerepo::entity::subtype::EnemyWaveOnPath *ent = static_cast<libgamerepo::entity::subtype::EnemyWaveOnPath*>(raw_ent.get());

            std::optional<entity::EntityId> path = ent->getPath()
                .transform([](auto rel) { return rel.getId(); });

            std::vector<entity::EntityId> enemyTypes;
            std::transform(ent->getEnemyTypes().begin(), ent->getEnemyTypes().end(),
                std::back_inserter(enemyTypes),
                [](auto rel) { return rel.getId(); });

            return entity::Entity {
               ent->getMetadata().getId(),
               entity::EntityType::EnemyWaveOnPath,
               ent->getMetadata().getName(),
               entity::EnemyWaveOnPathProperties {
                   path,
                   enemyTypes,
                   ent->getSpawnRate(),
               },
            };
        }
        case libgamerepo::entity::EntityType::GameMap: {
            libgamerepo::entity::subtype::GameMap *ent = static_cast<libgamerepo::entity::subtype::GameMap*>(raw_ent.get());

            std::optional<entity::EntityId> background = ent->getGameMapBackground()
                .transform([](auto rel) { return rel.getId(); });

            std::vector<entity::EntityId> spots;
            std::transform(ent->getSpots().begin(), ent->getSpots().end(),
                std::back_inserter(spots),
                [](auto rel) { return rel.getId(); });

            std::vector<entity::EntityId> paths;
            std::transform(ent->getPaths().begin(), ent->getPaths().end(),
                std::back_inserter(paths),
                [](auto rel) { return rel.getId(); });

            return entity::Entity {
               ent->getMetadata().getId(),
               entity::EntityType::GameMap,
               ent->getMetadata().getName(),
               entity::GameMapProperties {
                    background,
                    spots,
                    paths,
               },
            };
        }
        case libgamerepo::entity::EntityType::GameMapBackground: {
            libgamerepo::entity::subtype::GameMapBackground *ent = static_cast<libgamerepo::entity::subtype::GameMapBackground*>(raw_ent.get());

            std::vector<std::vector<std::optional<entity::EntityId>>> tiles;
            std::transform(ent->getTiles().begin(), ent->getTiles().end(),
                std::back_inserter(tiles),
                [](const auto& innerVec) {
                    std::vector<std::optional<entity::EntityId>> innerResult;

                    std::transform(innerVec.begin(), innerVec.end(),
                        std::back_inserter(innerResult),
                        [](auto maybe_rel) { return maybe_rel.transform([](auto rel) { return rel.getId(); }); });

                    return innerResult;
            });


            return entity::Entity {
               ent->getMetadata().getId(),
               entity::EntityType::GameMapBackground,
               ent->getMetadata().getName(),
               entity::GameMapBackgroundProperties {
                   ent->getCellSize(),
                   ent->getHeight(),
                   ent->getWidth(),
                   tiles,
               },
            };
        }
        case libgamerepo::entity::EntityType::HealingAbility: {
            libgamerepo::entity::subtype::HealingAbility *ent = static_cast<libgamerepo::entity::subtype::HealingAbility*>(raw_ent.get());

            return entity::Entity {
               ent->getMetadata().getId(),
               entity::EntityType::Ability,
               ent->getMetadata().getName(),
               entity::AbilityProperties(entity::HealingAbilityProperties {
                    ent->getHP(),
               }),
            };
        }
        case libgamerepo::entity::EntityType::SlownessEffect: {
            libgamerepo::entity::subtype::SlownessEffect *ent = static_cast<libgamerepo::entity::subtype::SlownessEffect*>(raw_ent.get());

            return entity::Entity {
               ent->getMetadata().getId(),
               entity::EntityType::Effect,
               ent->getMetadata().getName(),
               entity::SlownessEffectProperties {
                   ent->getRange(),
                   ent->getDuration(),
                   ent->getRate(),
                   ent->getMultiplier(),
                   ent->getSlownessDuration(),
               },
            };
        }
        case libgamerepo::entity::EntityType::Texture: {
            libgamerepo::entity::subtype::Texture *ent = static_cast<libgamerepo::entity::subtype::Texture*>(raw_ent.get());

            std::optional<entity::ImageData> image = ent->getImage()
                .transform([](auto img) { 
                        return entity::ImageData { 
                            img.extension,
                            img.bytes,
                        };
                });

            return entity::Entity {
               ent->getMetadata().getId(),
               entity::EntityType::Texture,
               ent->getMetadata().getName(),
               entity::TextureProperties {
                   image,
               },
            };
        }
        case libgamerepo::entity::EntityType::TowerSpot: {
            libgamerepo::entity::subtype::TowerSpot *ent = static_cast<libgamerepo::entity::subtype::TowerSpot*>(raw_ent.get());

            std::optional<entity::EntityId> texture = ent->getTexture()
                .transform([](auto rel) { return rel.getId(); });

            std::vector<std::pair<uint32_t, entity::EntityId>> buildableTowers;
            std::transform(ent->getBuildableTowers().begin(), ent->getBuildableTowers().end(),
                std::back_inserter(buildableTowers),
                [](auto cost_rel) -> std::pair<uint32_t, entity::EntityId> { 
                    return {cost_rel.first, cost_rel.second.getId()};
                });

            return entity::Entity {
               ent->getMetadata().getId(),
               entity::EntityType::TowerSpot,
               ent->getMetadata().getName(),
               entity::TowerSpotProperties {
                    ent->getX(),
                    ent->getY(),
                    texture,
                    buildableTowers,
               },
            };
        }
        case libgamerepo::entity::EntityType::TowerType: {
            libgamerepo::entity::subtype::TowerType *ent = static_cast<libgamerepo::entity::subtype::TowerType*>(raw_ent.get());

            std::optional<entity::EntityId> texture = ent->getTexture()
                .transform([](auto rel) { return rel.getId(); });

            std::optional<entity::EntityId> damageType = ent->getDamageType()
                .transform([](auto rel) { return rel.getId(); });

            std::vector<std::pair<uint32_t, entity::EntityId>> promotions;
            std::transform(ent->getPromotions().begin(), ent->getPromotions().end(),
                std::back_inserter(promotions),
                [](auto cost_rel) -> std::pair<uint32_t, entity::EntityId> { 
                    return {cost_rel.first, cost_rel.second.getId()};
                });

            return entity::Entity {
               ent->getMetadata().getId(),
               entity::EntityType::TowerType,
               ent->getMetadata().getName(),
               entity::TowerTypeProperties {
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

hierarchy::HierarchyViewModel
repository_mapping::repoToHierarchy(libgamerepo::repository::GameRepository repo) {
    std::vector<entity::Entity> entities;

    for (const auto & [_, ent] : repo.getEntities()) {
        entities.push_back(repoEntityToEditorEntity(ent));
    }

    return std::move(hierarchy::HierarchyViewModel(std::move(entities), repo.getNextId()));
}

/*
libgamerepo::repository::GameRepository 
repository_mapping::hierarchyToRepo(hierarchy::HierarchyViewModel hier) {
    return hierarchy::HierarchyViewModel();
}
*/
