#pragma once

#include "raylib.h"

#include <optional>
#include <utility>
#include <vector>

namespace map_view {
std::optional<Vector2>
DrawMapView(float width, float height,
            const std::vector<std::pair<double, double>> *waypoints,
            bool isPlacingWaypoint);
}