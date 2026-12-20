#pragma once

#include "editor/entity.h"

#include <vector>

namespace hierarchy::relationships {
std::vector<entity::EntityId>
GetIncludedEntityIds(const entity::EntityProperties &properties);

bool CanAddIncludedReference(const entity::Entity &parent,
                             const entity::Entity &child);

bool AddIncludedReference(entity::Entity &parent, const entity::Entity &child);

bool RemoveIncludedReference(entity::Entity &parent,
                             const entity::Entity &child);
} // namespace hierarchy::relationships