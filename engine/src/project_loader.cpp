#include "engine/project_loader.h"

#include <climits>
#include <cmath>
#include <sstream>
#include <stdexcept>
#include <utility>

#include "libgamerepo/entity/subtypes.h"
#include "raylib.h"

namespace engine {
namespace dto = libgamerepo::entity::subtype;

static Texture2D loadTexture(const dto::ImageData &image) {
    const auto &bytes = image.bytes;

    if (bytes.empty() || bytes.size() > INT_MAX)
        return {};

    Image decoded = LoadImageFromMemory(image.extension.c_str(), bytes.data(),
                                        static_cast<int>(bytes.size()));

    if (!IsImageValid(decoded))
        return {};

    Texture2D texture = LoadTextureFromImage(decoded);
    UnloadImage(decoded);

    return texture;
}

ProjectLoader::~ProjectLoader() {
    for (auto &[id, texture] : textures_) {
        if (texture.image.id != 0)
            UnloadTexture(texture.image);
    }
}

const EnemyWave &ProjectLoader::load(const std::filesystem::path &folder,
                                     GameState &game) {
    if (repo_)
        throw std::logic_error("Project already loaded");

    auto result = libgamerepo::repository::GameRepository::read(folder);

    if (!result) {
        std::ostringstream error;
        error << folder << ": " << result.error();

        throw std::runtime_error(error.str());
    }

    repo_.emplace(std::move(*result));

    const auto &entities = repo_->getEntities();

    auto texture = [&](auto ref) -> const Texture * {
        if (!ref)
            return nullptr;

        const auto id = ref->getId();

        auto [it, inserted] = textures_.try_emplace(id);

        if (inserted) {
            const auto &source =
                dynamic_cast<const dto::Texture &>(*entities.at(id));
            const auto &image = source.getImage();

            if (image) {
                auto &gpu = it->second.image;

                gpu = loadTexture(*image);

                if (!IsTextureValid(gpu)) {
                    TraceLog(LOG_WARNING, "Cannot load texture %u (%s)", id,
                             image->extension.c_str());

                    gpu = {};
                    return nullptr;
                }

                GenTextureMipmaps(&gpu);
                SetTextureFilter(gpu, TEXTURE_FILTER_TRILINEAR);
            }
        }

        return it->second.image.id != 0 ? &it->second : nullptr;
    };

    for (const auto &[id, entity] : entities) {
        const auto *src = entity.get();

        if (auto path = dynamic_cast<const dto::EnemyPath *>(src))
            paths_[id].waypoints = path->getWaypoints();

        if (dynamic_cast<const dto::TowerType *>(src))
            towers_.try_emplace(id);

        auto base = dynamic_cast<const dto::Effect *>(src);
        if (!base)
            continue;

        std::unique_ptr<Effect> effect;

        if (auto hit = dynamic_cast<const dto::DamageEffect *>(base)) {
            auto damage = std::make_unique<Damage>();

            damage->damage = hit->getDamage();

            effect = std::move(damage);
        } else if (auto p = dynamic_cast<const dto::PoisoningEffect *>(base)) {
            auto poison = std::make_unique<Poisoning>();

            poison->damage = p->getDamage();
            poison->poisoningDuration = p->getPoisoningDuration();
            poison->poisoningRate = p->getPoisoningRate();

            effect = std::move(poison);
        } else if (auto s = dynamic_cast<const dto::SlownessEffect *>(base)) {
            auto slow = std::make_unique<Slowness>();

            slow->multiplier = s->getMultiplier();
            slow->slownessDuration = s->getSlownessDuration();

            effect = std::move(slow);
        } else {
            throw std::runtime_error("Unknown effect");
        }

        effect->range = base->getRange();
        effect->duration = base->getDuration();
        effect->rate = base->getRate();

        effects_[id] = std::move(effect);
    }

    for (const auto &[id, entity] : entities) {
        if (auto src = dynamic_cast<const dto::DamageType *>(entity.get())) {
            auto &type = attacks_[id];

            type.texture = texture(src->getTexture());

            switch (src->getKind()) {
            case dto::DamageKind::projectile:
                type.kind = DamageKind::Projectile;
                break;

            case dto::DamageKind::instantReach:
                type.kind = DamageKind::InstantReach;
                break;

            case dto::DamageKind::homingProjectile:
                type.kind = DamageKind::HomingProjectile;
                break;
            }

            for (const auto &ref : src->getEffects())
                type.effects.push_back(effects_.at(ref.getId()).get());
        }

        if (auto src = dynamic_cast<const dto::EnemyType *>(entity.get())) {
            auto &enemy = enemies_[id];

            enemy.texture = texture(src->getTexture());
            enemy.speed = src->getSpeed();
            enemy.HPs = src->getHP();
            enemy.reward = src->getReward();

            for (const auto &[ref, multiplier] : src->getEffectMultipliers())
                enemy.effectMultipliers[effects_.at(ref.getId()).get()] =
                    multiplier;
        }
    }

    auto options = [&](const auto &list) {
        std::vector<TowerOption> out;

        for (const auto &[price, ref] : list)
            out.emplace_back(price, &towers_.at(ref.getId()));

        return out;
    };

    auto attack = [&](auto ref) {
        return ref ? &attacks_.at(ref->getId()) : nullptr;
    };

    for (auto &[id, tower] : towers_) {
        const auto &src =
            dynamic_cast<const dto::TowerType &>(*entities.at(id));

        if (src.getCooldown() > INT_MAX)
            throw std::runtime_error("Tower cooldown too large");

        tower.texture = texture(src.getTexture());
        tower.damageType = attack(src.getDamageType());
        tower.attackRange = src.getAttachRange();
        tower.cooldown = static_cast<int>(src.getCooldown());
        tower.sellPrice = src.getSellPrice();
        tower.promotions = options(src.getPromotions());
    }

    const auto &level = dynamic_cast<const dto::GameLevel &>(*entities.at(0));
    const auto mapRef = level.getGameMap();

    if (!mapRef || !level.getInitialPlayerHPs() ||
        level.getInitialPlayerMoney() > INT32_MAX ||
        level.getInitialPlayerHPs() > INT32_MAX)
        throw std::runtime_error("Invalid map, base HP or money");

    const auto &map =
        dynamic_cast<const dto::GameMap &>(*entities.at(mapRef->getId()));

    std::vector<EngineAbility> abilities;

    for (const auto &ref : level.getAbilities()) {
        const auto &ability =
            dynamic_cast<const dto::Ability &>(*entities.at(ref.getId()));

        if (auto damage = dynamic_cast<const dto::DamageAbility *>(&ability)) {
            auto type = attack(damage->getDamageType());

            if (!type)
                throw std::runtime_error("Ability has no damage type");

            abilities.emplace_back(ability, 3.0, type);
        } else {
            abilities.emplace_back(ability, 5.0);
        }
    }

    GameState initial(static_cast<int32_t>(level.getInitialPlayerMoney()),
                      static_cast<int32_t>(level.getInitialPlayerHPs()),
                      std::move(abilities));

    for (const auto &ref : map.getSpots()) {
        const auto &src =
            dynamic_cast<const dto::TowerSpot &>(*entities.at(ref.getId()));

        EngineTowerSpot spot(ref.getId(), src.getX(), src.getY(),
                             options(src.getBuildableTowers()));

        spot.setTexture(texture(src.getTexture()));
        initial.addTowerSpot(spot);
    }

    const auto &order = level.getEnemyWaves();

    if (order.empty())
        throw std::runtime_error("No waves in level");

    EnemyWave *previous = nullptr;

    for (const auto &ref : order) {
        const auto &src =
            dynamic_cast<const dto::EnemyWave &>(*entities.at(ref.getId()));

        auto [it, inserted] = waves_.try_emplace(ref.getId());

        if (!inserted || !src.getDuration() || src.getPaths().empty())
            throw std::runtime_error("Duplicate or invalid wave");

        auto &wave = it->second;
        wave.duration = src.getDuration();

        for (const auto &route : src.getPaths()) {
            const auto &lane = dynamic_cast<const dto::EnemyWaveOnPath &>(
                *entities.at(route.getId()));
            const auto pathRef = lane.getPath();

            if (!pathRef || !lane.getSpawnRate() ||
                lane.getEnemyTypes().empty())
                throw std::runtime_error("Invalid wave route");

            const auto &path = paths_.at(pathRef->getId());

            if (path.waypoints.size() < 2)
                throw std::runtime_error("Path needs at least two waypoins");

            EnemyWaveOnPath entry{&path, {}, lane.getSpawnRate()};

            for (const auto &type : lane.getEnemyTypes()) {
                const auto &enemy = enemies_.at(type.getId());

                if (!enemy.HPs || !std::isfinite(enemy.speed) ||
                    enemy.speed <= 0)
                    throw std::runtime_error("Invalid enemy HP or speed");

                entry.enemyTypes.push_back(&enemy);
            }

            wave.paths.push_back(std::move(entry));
        }

        if (previous)
            previous->nextWave = &wave;

        previous = &wave;
    }

    game = std::move(initial);

    return waves_.at(order.front().getId());
}
} // namespace engine
