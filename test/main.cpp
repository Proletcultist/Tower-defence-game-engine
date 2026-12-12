#include <iostream>
#include <filesystem>
#include <map>
#include <memory>
#include "libgamerepo/repository/repository.h"
#include "libgamerepo/repository/repository_error.h"
#include "libgamerepo/entity/subtypes.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/index_entry.h"

using namespace libgamerepo;

int main() {
    std::filesystem::path pwd = std::filesystem::current_path();

    {
        auto res = repository::GameRepository::create(pwd);
        if (!res) {
            std::cout << "Nope" << std::endl;
            return -1;
        }

        std::cout << "Yep" << std::endl;

        res->createEntity<libgamerepo::entity::subtype::PoisoningEffect>();
        res->createEntity<libgamerepo::entity::subtype::GameLevel>();
        res->createEntity<libgamerepo::entity::subtype::DamageAbility>();
        res->createEntity<libgamerepo::entity::subtype::DamageEffect>();
        res->createEntity<libgamerepo::entity::subtype::DamageType>();
        res->createEntity<libgamerepo::entity::subtype::EnemyPath>();
        res->createEntity<libgamerepo::entity::subtype::EnemyType>();
        res->createEntity<libgamerepo::entity::subtype::EnemyWave>();
        res->createEntity<libgamerepo::entity::subtype::EnemyWaveOnPath>();
        res->createEntity<libgamerepo::entity::subtype::GameMap>();
        res->createEntity<libgamerepo::entity::subtype::GameMapBackground>();
        res->createEntity<libgamerepo::entity::subtype::HealingAbility>();
        res->createEntity<libgamerepo::entity::subtype::SlownessEffect>();
        res->createEntity<libgamerepo::entity::subtype::Texture>();
        res->createEntity<libgamerepo::entity::subtype::TowerSpot>();
        res->createEntity<libgamerepo::entity::subtype::TowerType>();

        res->flush();
    }

    auto res = repository::GameRepository::open(pwd);
    if (!res) {
        std::cout << "Failed to open" << std::endl;
        return -1;
    }

    const std::unique_ptr<libgamerepo::entity::Entity> &level_ent = res->getEntities().at(1);
    if (level_ent->getMetadata().getType() != libgamerepo::entity::EntityType::GameLevel) {
        std::cout << "Wrong type of level entity" << std::endl;
        return -1;
    }
    libgamerepo::entity::subtype::GameLevel level = *static_cast<libgamerepo::entity::subtype::GameLevel*>(res->getEntities().at(1).get());

    std::cout << "id: " << level.getMetadata().getId() << std::endl;
    std::cout << "name: " << level.getMetadata().getName() << std::endl;

    libgamerepo::entity::subtype::GameLevel new_level = libgamerepo::entity::subtype::GameLevel(
            level.getMetadata().getId(),
            "Zozin",
            123,
            entity::IncludeEntityRelationship<entity::subtype::GameMap>(1),
            {entity::IncludeEntityRelationship<entity::subtype::Ability>(2), entity::IncludeEntityRelationship<entity::subtype::Ability>(3)},
            {});
    res->writeEntity(new_level);

    res->flush();

    return 0;
}
