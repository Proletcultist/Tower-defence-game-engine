#pragma once

#include <variant>

namespace libgamerepo {
namespace entity {
namespace error {
class MissingField;
class WrongBsonValueType;
class WrongEntityTypeValue;
class WrongEntityRelationKindValue;
class FieldDeserializationError;
class UnexpectedEntityType;
class WrongDamageKindValue;
using EntityDeserializationError =
    std::variant<MissingField, WrongBsonValueType, WrongEntityTypeValue,
                 FieldDeserializationError, UnexpectedEntityType,
                 WrongEntityRelationKindValue, WrongDamageKindValue>;
} // namespace error
} // namespace entity
} // namespace libgamerepo
