#pragma once

#include "editor/entity_properties.h"
#include "editor/hierarchy_view_model.h"

#include <optional>

namespace inspector::map_properties {
void DrawGameMapBackgroundProperties(
    entity::GameMapBackgroundProperties &properties,
    entity::EntityId backgroundId, hierarchy::HierarchyViewModel &viewModel);

void DrawGameMapProperties(entity::GameMapProperties &properties,
                           const hierarchy::HierarchyViewModel &viewModel);

void DrawTextureProperties(entity::TextureProperties &properties,
                           entity::EntityId textureId,
                           std::optional<entity::EntityId> &pendingTextureId);

void DrawLevelProperties(entity::LevelProperties &properties,
                         const hierarchy::HierarchyViewModel &viewModel);

void DrawEnemyPathProperties(
    entity::EnemyPathProperties &properties, entity::EntityId pathId,
    std::optional<entity::EntityId> &pendingWaypointPathId);
} // namespace inspector::map_properties
