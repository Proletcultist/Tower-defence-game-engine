#pragma once

#include <optional>

#include "raylib.h"

namespace map_view {
struct MapCell {
    int x;
    int y;
};

std::optional<Vector2> ScreenToMapPosition(Vector2 screenPosition,
                                           Rectangle mapBounds);

std::optional<MapCell> ScreenToMapCell(Vector2 screenPosition,
                                       Rectangle mapBounds, int cellSize);

Vector2 MapCellCenter(MapCell cell, int cellSize);
} // namespace map_view