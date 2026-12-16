#pragma once

#include <cstdint>
#include <expected>
#include <memory>
#include <optional>
#include <set>
#include <string>

#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/entity.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/subtype/texture.h"
#include "libgamerepo/entity/type.h"

namespace libgamerepo {
namespace entity {
namespace subtype {
class GameMapBackground : public Entity {
    friend class Entity;

  private:
    double cellSize;
    const uint32_t height;
    const uint32_t width;
    const std::vector<
        std::vector<std::optional<IncludeEntityRelationship<Texture>>>>
        tiles;

    static std::expected<std::unique_ptr<GameMapBackground>,
                         error::EntityDeserializationError>
    fromMetaAndPropertiesBson(EntityMetadata meta,
                              bsoncxx::document::view bson);
    bsoncxx::document::value getPropertiesAsBson() const override;
    std::set<AnyRelationship> getForwardRelationships() const override {
        std::set<AnyRelationship> ret;

        for (const auto &row : tiles) {
            for (const auto &rel : row) {
                if (rel) {
                    ret.emplace(rel->toAny());
                }
            }
        }

        return ret;
    }

  public:
    GameMapBackground(
        uint32_t id, std::string name, double cellSize, uint32_t height,
        uint32_t width,
        std::vector<
            std::vector<std::optional<IncludeEntityRelationship<Texture>>>>
            tiles)
        : Entity(entity::EntityMetadata(id, EntityType::GameMapBackground,
                                        std::move(name))),
          cellSize(cellSize), height(height), width(width),
          tiles(std::move(tiles)) {}
    GameMapBackground(uint32_t id)
        : GameMapBackground(id, "GameMapBackground", 0.0, 0, 0, {}) {}

    double getCellSize() const { return cellSize; }
    uint32_t getHeight() const { return height; }
    uint32_t getWidth() const { return width; }
    const std::vector<
        std::vector<std::optional<IncludeEntityRelationship<Texture>>>> &
    getTiles() const {
        return tiles;
    }
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
