#pragma once

#include <memory>
#include <string>
#include <variant>

#include "bsoncxx/types.hpp"
#include "libgamerepo/entity/type.h"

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
using EntityDeserializationError = std::variant<MissingField, WrongBsonValueType, WrongEntityTypeValue,
                     FieldDeserializationError, UnexpectedEntityType,
                     WrongEntityRelationKindValue, WrongDamageKindValue>;

class MissingField {};

class WrongDamageKindValue {};

class WrongBsonValueType {
  private:
    const bsoncxx::type expected_type;

  public:
    WrongBsonValueType(bsoncxx::type expected_type)
        : expected_type(expected_type) {}

    const bsoncxx::type &getExpectedType() const { return expected_type; }
};

class WrongEntityTypeValue {};

class WrongEntityRelationKindValue {};

class UnexpectedEntityType {
  private:
    const entity::EntityType actualType;

  public:
    UnexpectedEntityType(entity::EntityType actualType)
        : actualType(actualType) {}
    entity::EntityType getActualType() { return actualType; }
};

class FieldDeserializationError {
  private:
    const std::string name;
    std::unique_ptr<EntityDeserializationError> err;

  public:
    FieldDeserializationError(std::string name, EntityDeserializationError err)
        : name(name),
          err(std::make_unique<EntityDeserializationError>(std::move(err))) {}

    const std::string &getName() const { return name; }
    const EntityDeserializationError &getError() const { return *err; }
};
} // namespace error
} // namespace entity
} // namespace libgamerepo
