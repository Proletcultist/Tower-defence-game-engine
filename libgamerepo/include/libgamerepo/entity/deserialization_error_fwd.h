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
class WrongEntityType;
using EntityDeserializationError = std::variant<MissingField, WrongBsonValueType, WrongEntityTypeValue,
                     FieldDeserializationError, WrongEntityType,
                     WrongEntityRelationKindValue>;
}
}
}
