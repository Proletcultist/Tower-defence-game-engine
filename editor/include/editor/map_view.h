#pragma once

#include "editor/hierarchy_view_model.h"
#include "raylib.h"

#include <optional>
#include <utility>
#include <vector>

namespace map_view {
std::optional<Vector2>
DrawMapView(float width, float height,
            const RenderTexture2D &gamePreviewTexture,
            const std::vector<std::pair<double, double>> *waypoints,
            bool isPlacingWaypoint);

void DrawGamePreview(RenderTexture2D target, const hierarchy::HierarchyViewModel &hier);
}
