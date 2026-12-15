#include "editor/map_coordinates.h"

#include <cmath>

namespace map_view {
std::optional<Vector2> ScreenToMapPosition(Vector2 screenPosition,
                                           Rectangle mapBounds) {
    if (mapBounds.width <= 0.0f || mapBounds.height <= 0.0f ||
        screenPosition.x < mapBounds.x || screenPosition.y < mapBounds.y ||
        screenPosition.x >= mapBounds.x + mapBounds.width ||
        screenPosition.y >= mapBounds.y + mapBounds.height) {
        return std::nullopt;
    }

    return Vector2{screenPosition.x - mapBounds.x,
                   screenPosition.y - mapBounds.y};
}

std::optional<MapCell> ScreenToMapCell(Vector2 screenPosition,
                                       Rectangle mapBounds, int cellSize) {
    if (cellSize <= 0) {
        return std::nullopt;
    }

    const std::optional<Vector2> position =
        ScreenToMapPosition(screenPosition, mapBounds);

    if (!position) {
        return std::nullopt;
    }

    return MapCell{static_cast<int>(std::floor(position->x / cellSize)),
                   static_cast<int>(std::floor(position->y / cellSize))};
}

Vector2 MapCellCenter(MapCell cell, int cellSize) {
    if (cellSize <= 0) {
        return Vector2{0.0f, 0.0f};
    }

    return Vector2{(static_cast<float>(cell.x) + 0.5f) * cellSize,
                   (static_cast<float>(cell.y) + 0.5f) * cellSize};
}
} // namespace map_view