#pragma once

#include "editor/hierarchy_view_model.h"

#include <optional>

namespace inspector {
void DrawInspectorPanel(float width, float height,
                        hierarchy::HierarchyViewModel &viewModel,
                        std::optional<entity::EntityId> &pendingWaypointPathId,
                        std::optional<entity::EntityId> &pendingTextureId);
}
