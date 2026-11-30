#pragma once

#include <cstdint>
#include <expected>
#include <string>

#include "bsoncxx/builder/basic/array.hpp"
#include "libgamerepo/entity/deserialization_error.h"
#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "bsoncxx/types.hpp"
#include "bsoncxx/types/bson_value/view.hpp"
#include "bsoncxx/document/element.hpp"

static std::expected<bsoncxx::types::bson_value::view,
                     EntityDeserializationError>
getBsonFieldValue(bsoncxx::document::view bson, std::string fieldname) {
    bsoncxx::document::element elem = bson[fieldname];
    if (!elem) {
        return std::unexpected(MissingField());
    } else {
        return elem.get_value();
    }
}

static std::expected<int32_t, EntityDeserializationError>
getBsonValueAsI32(bsoncxx::types::bson_value::view val) {
    if (val.type() != bsoncxx::type::k_int32) {
        return std::unexpected(WrongBsonValueType(bsoncxx::type::k_int32));
    } else {
        return val.get_int32();
    }
}

static std::expected<std::string, EntityDeserializationError>
getBsonValueAsString(bsoncxx::types::bson_value::view val) {
    if (val.type() != bsoncxx::type::k_string) {
        return std::unexpected(WrongBsonValueType(bsoncxx::type::k_string));
    } else {
        return std::string(val.get_string());
    }
}

static std::expected<bsoncxx::document::view, EntityDeserializationError>
getBsonValueAsBsonDocument(bsoncxx::types::bson_value::view val) {
    if (val.type() != bsoncxx::type::k_document) {
        return std::unexpected(WrongBsonValueType(bsoncxx::type::k_document));
    } else {
        return val.get_document();
    }
}

static std::expected<bsoncxx::array::view, EntityDeserializationError>
getBsonValueAsBsonArray(bsoncxx::types::bson_value::view val) {
    if (val.type() != bsoncxx::type::k_array) {
        return std::unexpected(WrongBsonValueType(bsoncxx::type::k_array));
    } else {
        return val.get_array();
    }
}

template <class T, class F> static auto foldBsonArrayToVector(F deserializer) {
    return [deserializer](bsoncxx::array::view arr)
               -> std::expected<std::vector<T>, EntityDeserializationError> {
        std::vector<T> ret;
        for (bsoncxx::array::element el : arr) {
            std::expected<T, EntityDeserializationError> expected_val =
                deserializer(el.get_value());
            if (!expected_val) {
                return std::unexpected(std::move(expected_val).error());
            }
            ret.push_back(*expected_val);
        }
        return ret;
    };
}

static auto addFieldNameContext(std::string name) {
    return
        [name](EntityDeserializationError err) -> EntityDeserializationError {
            return FieldDeserializationError(name, std::move(err));
        };
}
