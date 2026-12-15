#include <memory>
#include <bit>
#include <cstdint>
#include <expected>

#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/types/bson_value/view.hpp"
#include "bsoncxx/types/bson_value/value.hpp"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/type.h"
#include "libgamerepo/entity/subtype/texture.h"
#include "libgamerepo/bson_utils.h"

using namespace libgamerepo;

bsoncxx::document::value
entity::subtype::Texture::getPropertiesAsBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::types::bson_value::value image = getImage()
                                        .transform(&ImageData::toBson)
                                        .transform([](auto i) { return bsoncxx::types::bson_value::value(i.view()); })
                                        .value_or(bsoncxx::types::b_null{});

    return bsoncxx::builder::basic::make_document(kvp("image", image));
}

std::expected<std::unique_ptr<entity::subtype::Texture>,
              entity::error::EntityDeserializationError>
entity::subtype::Texture::fromMetaAndPropertiesBson(
    entity::EntityMetadata meta, bsoncxx::document::view bson) {

    auto expected_image = bsonutils::getBsonFieldValue(bson, "image")
                            .and_then(bsonutils::unwrapBsonOptionalValue<ImageData>([](auto val) {
                                return bsonutils::getBsonValueAsBsonDocument(val)
                                        .and_then(ImageData::fromBson);
                            }))
                            .transform_error(bsonutils::addFieldNameContext("image"));
    if (!expected_image) {
        return std::unexpected(std::move(expected_image).error());
    }
    std::optional<ImageData> image = *expected_image;

    return std::make_unique<Texture>(Texture(meta.getId(), std::move(meta.getName()), image));
}

std::expected<entity::subtype::ImageData, entity::error::EntityDeserializationError>
entity::subtype::ImageData::fromBson(bsoncxx::document::view bson) {
    auto expected_extension =
        bsonutils::getBsonFieldValue(bson, "extension")
            .and_then(bsonutils::getBsonValueAsString)
            .transform_error(bsonutils::addFieldNameContext("extension"));
    if (!expected_extension) {
        return std::unexpected(std::move(expected_extension).error());
    }
    std::string extension = *expected_extension;

    auto expected_bytes = bsonutils::getBsonFieldValue(bson, "bytes")
            .and_then(bsonutils::getBsonValueAsBytes)
            .transform_error(bsonutils::addFieldNameContext("bytes"));
    if (!expected_bytes) {
        return std::unexpected(std::move(expected_bytes).error());
    }
    std::vector<uint8_t> bytes = *expected_bytes;

    return ImageData(std::move(extension), std::move(bytes));
}

bsoncxx::document::value
entity::subtype::ImageData::toBson() const {
    using bsoncxx::builder::basic::kvp;

    return bsoncxx::builder::basic::make_document(
        kvp("extension", bsoncxx::types::b_string{extension}),
        kvp("bytes", bsoncxx::types::b_binary{bsoncxx::binary_sub_type::k_binary, static_cast<uint32_t>(bytes.size()), bytes.data()}));
}
