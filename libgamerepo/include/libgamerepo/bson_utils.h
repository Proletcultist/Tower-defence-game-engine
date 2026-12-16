#pragma once

#include <cstdint>
#include <expected>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "bsoncxx/builder/basic/array.hpp"
#include "bsoncxx/document/element.hpp"
#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "bsoncxx/types.hpp"
#include "bsoncxx/types/bson_value/view.hpp"
#include "libgamerepo/entity/deserialization_error.h"

namespace libgamerepo {
namespace bsonutils {

std::expected<
    bsoncxx::types::bson_value::view,
    entity::error::
        EntityDeserializationError> static getBsonFieldValue(bsoncxx::document::
                                                                 view bson,
                                                             std::string
                                                                 fieldname) {
    bsoncxx::document::element elem = bson[fieldname];
    if (!elem) {
        return std::unexpected(entity::error::MissingField());
    } else {
        return elem.get_value();
    }
}

std::expected<
    std::vector<uint8_t>,
    entity::error::
        EntityDeserializationError> static getBsonValueAsBytes(bsoncxx::types::
                                                                   bson_value::
                                                                       view
                                                                           val) {
    if (val.type() != bsoncxx::type::k_binary) {
        return std::unexpected(
            entity::error::WrongBsonValueType(bsoncxx::type::k_binary));
    } else {
        bsoncxx::types::b_binary binary = val.get_binary();
        return std::vector<uint8_t>(binary.bytes, binary.bytes + binary.size);
    }
}

std::expected<
    bsoncxx::types::b_int32,
    entity::error::
        EntityDeserializationError> static getBsonValueAsBsonI32(bsoncxx::types::
                                                                     bson_value::
                                                                         view
                                                                             val) {
    if (val.type() != bsoncxx::type::k_int32) {
        return std::unexpected(
            entity::error::WrongBsonValueType(bsoncxx::type::k_int32));
    } else {
        return val.get_int32();
    }
}

std::expected<
    bsoncxx::types::b_double,
    entity::error::
        EntityDeserializationError> static getBsonValueAsBsonDouble(bsoncxx::types::
                                                                        bson_value::view
                                                                            val) {
    if (val.type() != bsoncxx::type::k_double) {
        return std::unexpected(
            entity::error::WrongBsonValueType(bsoncxx::type::k_double));
    } else {
        return val.get_double();
    }
}

std::expected<
    std::string,
    entity::error::
        EntityDeserializationError> static getBsonValueAsString(bsoncxx::types::
                                                                    bson_value::
                                                                        view
                                                                            val) {
    if (val.type() != bsoncxx::type::k_string) {
        return std::unexpected(
            entity::error::WrongBsonValueType(bsoncxx::type::k_string));
    } else {
        return std::string(val.get_string());
    }
}

std::expected<
    bsoncxx::document::view,
    entity::error::
        EntityDeserializationError> static getBsonValueAsBsonDocument(bsoncxx::types::
                                                                          bson_value::view
                                                                              val) {
    if (val.type() != bsoncxx::type::k_document) {
        return std::unexpected(
            entity::error::WrongBsonValueType(bsoncxx::type::k_document));
    } else {
        return val.get_document();
    }
}

std::expected<
    bsoncxx::array::view,
    entity::error::
        EntityDeserializationError> static getBsonValueAsBsonArray(bsoncxx::types::
                                                                       bson_value::view
                                                                           val) {
    if (val.type() != bsoncxx::type::k_array) {
        return std::unexpected(
            entity::error::WrongBsonValueType(bsoncxx::type::k_array));
    } else {
        return val.get_array();
    }
}

template <class T, class F>
static auto unwrapBsonOptionalValue(F deserializer) {
    return [deserializer](bsoncxx::types::bson_value::view val)
               -> std::expected<std::optional<T>,
                                entity::error::EntityDeserializationError> {
        if (val.type() == bsoncxx::type::k_null) {
            return std::nullopt;
        } else {
            return deserializer(val);
        }
    };
}

template <class T, class F> static auto foldBsonArrayToVector(F deserializer) {
    return [deserializer](bsoncxx::array::view arr)
               -> std::expected<std::vector<T>,
                                entity::error::EntityDeserializationError> {
        std::vector<T> ret;
        for (bsoncxx::array::element el : arr) {
            std::expected<T, entity::error::EntityDeserializationError>
                expected_val = deserializer(el.get_value());
            if (!expected_val) {
                return std::unexpected(std::move(expected_val).error());
            }
            ret.push_back(*expected_val);
        }
        return ret;
    };
}

template <class T, class E, class F>
static auto foldBsonArrayToMap(F deserializer) {
    return [deserializer](bsoncxx::array::view arr)
               -> std::expected<std::map<T, E>,
                                entity::error::EntityDeserializationError> {
        std::map<T, E> ret;
        for (bsoncxx::array::element el : arr) {
            std::expected<std::pair<T, E>,
                          entity::error::EntityDeserializationError>
                expected_val = deserializer(el.get_value());
            if (!expected_val) {
                return std::unexpected(std::move(expected_val).error());
            }
            ret.emplace(expected_val->first, expected_val->second);
        }
        return ret;
    };
}

template <class T, class F> static auto foldBsonArrayToSet(F deserializer) {
    return [deserializer](bsoncxx::array::view arr)
               -> std::expected<std::set<T>,
                                entity::error::EntityDeserializationError> {
        std::set<T> ret;
        for (bsoncxx::array::element el : arr) {
            std::expected<T, entity::error::EntityDeserializationError>
                expected_val = deserializer(el.get_value());
            if (!expected_val) {
                return std::unexpected(std::move(expected_val).error());
            }
            ret.emplace(std::move(*expected_val));
        }
        return ret;
    };
}

static auto addFieldNameContext(std::string name) {
    return [name](entity::error::EntityDeserializationError err)
               -> entity::error::EntityDeserializationError {
        return entity::error::FieldDeserializationError(name, std::move(err));
    };
}
} // namespace bsonutils
} // namespace libgamerepo
