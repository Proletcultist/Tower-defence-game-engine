#pragma once

#include <cstdint>
#include <expected>
#include <memory>
#include <set>
#include <string>
#include <optional>

#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/entity.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/type.h"

namespace libgamerepo {
namespace entity {
namespace subtype {

class ImageData {
  private:
    // In format '.png'
    std::string extension;
    std::vector<uint8_t> bytes;
  public:
    ImageData(std::string extension, std::vector<uint8_t> bytes) 
        : extension(std::move(extension)), bytes(std::move(bytes)) {}

    static std::expected<ImageData, error::EntityDeserializationError>
    fromBson(bsoncxx::document::view bson);
    bsoncxx::document::value toBson() const;
};

class Texture : public Entity {
    friend class Entity;

  public:
    Texture(uint32_t id, std::string name,
                    std::optional<ImageData> image)
        : Entity(entity::EntityMetadata(id, EntityType::Texture,
                                        std::move(name))),
          image(image) {}
    Texture(uint32_t id) : Texture(id, "Texture", std::nullopt) {}

    const std::optional<ImageData> &getImage() const { return image; }

  private:
    const std::optional<ImageData> image;

    static std::expected<std::unique_ptr<Texture>, error::EntityDeserializationError>
    fromMetaAndPropertiesBson(EntityMetadata meta,
                              bsoncxx::document::view bson);
    bsoncxx::document::value getPropertiesAsBson() const override;
    std::set<AnyRelationship> getForwardRelationships() const override {
        return {};
    }
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
