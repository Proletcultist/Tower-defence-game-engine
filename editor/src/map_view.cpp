#include "editor/map_view.h"
#include "editor/map_coordinates.h"
#include "editor/hierarchy_view_model.h"
#include "editor/entity_properties.h"
#include "renderer/renderer.h"

#include "raylib.h"
#include "rlImGui.h"
#include "imgui.h"

#include <cstdio>
#include <string>
#include <utility>
#include <vector>
#include <optional>
#include <variant>

namespace map_view {
namespace {
constexpr int cellSize = 32;

void DrawGrid(ImDrawList *drawList, ImVec2 origin, ImVec2 size) {
    const ImU32 gridColor = IM_COL32(60, 100, 40, 255);

    for (float x = 0.0f; x <= size.x; x += cellSize) {
        drawList->AddLine(ImVec2(origin.x + x, origin.y),
                          ImVec2(origin.x + x, origin.y + size.y), gridColor,
                          1.0f);
    }

    for (float y = 0.0f; y <= size.y; y += cellSize) {
        drawList->AddLine(ImVec2(origin.x, origin.y + y),
                          ImVec2(origin.x + size.x, origin.y + y), gridColor,
                          1.0f);
    }
}

ImVec2 MapPositionToScreen(const std::pair<double, double> &position,
                           ImVec2 mapOrigin) {
    return ImVec2(mapOrigin.x + static_cast<float>(position.first),
                  mapOrigin.y + static_cast<float>(position.second));
}

void DrawWaypoints(ImDrawList *drawList, ImVec2 mapOrigin,
                   const std::vector<std::pair<double, double>> &waypoints) {
    if (waypoints.empty()) {
        return;
    }

    const ImU32 outlineColor = IM_COL32(25, 25, 25, 230);
    const ImU32 pathColor = IM_COL32(230, 45, 45, 255);

    for (std::size_t i = 1; i < waypoints.size(); ++i) {
        const ImVec2 from = MapPositionToScreen(waypoints[i - 1], mapOrigin);
        const ImVec2 to = MapPositionToScreen(waypoints[i], mapOrigin);

        drawList->AddLine(from, to, outlineColor, 7.0f);
        drawList->AddLine(from, to, pathColor, 3.5f);
    }

    for (std::size_t i = 0; i < waypoints.size(); ++i) {
        const ImVec2 point = MapPositionToScreen(waypoints[i], mapOrigin);

        ImU32 markerColor = pathColor;

        if (i == 0) {
            markerColor = IM_COL32(40, 200, 80, 255);
        } else if (i == waypoints.size() - 1) {
            markerColor = IM_COL32(50, 140, 255, 255);
        }

        drawList->AddCircleFilled(point, 9.0f, outlineColor, 20);
        drawList->AddCircleFilled(point, 6.0f, markerColor, 20);
    }
}

static std::optional<renderer::TowerData>
editorTowerSpotToRenderData(const hierarchy::HierarchyItem &entity) {

    if (!std::holds_alternative<entity::TowerSpotProperties>(entity.properties)) {
        return std::nullopt;
    }
    const entity::TowerSpotProperties &props = std::get<entity::TowerSpotProperties>(entity.properties);

    Vector2 pos = {(float) props.x, (float) props.y};
    return renderer::TowerData{
        pos, false, Texture2D{}
    };
}

static std::optional<std::reference_wrapper<const renderer::Path>>
editorPathToRenderData(const hierarchy::HierarchyItem &entity) {
    if (!std::holds_alternative<entity::EnemyPathProperties>(entity.properties)) {
        return std::nullopt;
    }
    const entity::EnemyPathProperties &props = std::get<entity::EnemyPathProperties>(entity.properties);

    return props.waypoints;
}

static std::optional<renderer::RenderData> 
hierarchyToRenderData(const hierarchy::HierarchyViewModel &hier) {
    renderer::RenderData scene;

    const hierarchy::LevelNode *levelNode = hier.GetOpenLevelRoot();
    if (levelNode == nullptr) {
        return std::nullopt;
    }

    const hierarchy::HierarchyItem *levelEntity = hier.FindEntity(levelNode->entityId);
    if (levelEntity == nullptr) {
        return std::nullopt;
    } else if (!std::holds_alternative<entity::LevelProperties>(levelEntity->properties)) {
        return std::nullopt;
    }

    const entity::LevelProperties &levelProps = std::get<entity::LevelProperties>(levelEntity->properties);
    if (!levelProps.gameMap) {
        return std::nullopt;
    }

    const hierarchy::HierarchyItem *mapEntity = hier.FindEntity(*levelProps.gameMap);
    if (mapEntity == nullptr) {
        return std::nullopt;
    } else if (!std::holds_alternative<entity::GameMapProperties>(mapEntity->properties)) {
        return std::nullopt;
    }

    const entity::GameMapProperties &mapProps = std::get<entity::GameMapProperties>(mapEntity->properties);

    scene.paths.reserve(mapProps.paths.size());
    scene.towers.reserve(mapProps.spots.size());

    for (entity::EntityId id : mapProps.paths) {
        const hierarchy::HierarchyItem *entity = hier.FindEntity(id);
        if (entity == nullptr) {
            continue;
        }

        std::optional<std::reference_wrapper<const renderer::Path>> renderData = editorPathToRenderData(*entity);
        if (renderData) {
            scene.paths.emplace_back(*renderData);
        }
    }

    for (entity::EntityId id : mapProps.spots) {
        const hierarchy::HierarchyItem *entity = hier.FindEntity(id);
        if (entity == nullptr) {
            continue;
        }

        std::optional<renderer::TowerData> renderData = editorTowerSpotToRenderData(*entity);
        if (renderData) {
            scene.towers.emplace_back(*renderData);
        }
    }

    return scene;
}


} // namespace

void DrawGamePreview(RenderTexture2D target, const hierarchy::HierarchyViewModel &hier) {
    std::optional<renderer::RenderData> renderData = hierarchyToRenderData(hier);
    if (renderData) {
        renderer::Renderer::drawScene(*renderData, target);
    }
}

std::optional<Vector2>
DrawMapView(float width, float height,
            const RenderTexture2D &gamePreviewTexture,
            const std::vector<std::pair<double, double>> *waypoints,
            bool isPlacingWaypoint) {
    ImGui::BeginChild("MapView", ImVec2(width, height), true);

    const ImVec2 canvasOrigin = ImGui::GetCursorScreenPos();
    const ImVec2 canvasSize = ImGui::GetContentRegionAvail();
    const ImVec2 canvasEnd(canvasOrigin.x + canvasSize.x,
                           canvasOrigin.y + canvasSize.y);

    const Rectangle mapBounds{canvasOrigin.x, canvasOrigin.y, canvasSize.x,
                              canvasSize.y};

    ImDrawList *drawList = ImGui::GetWindowDrawList();
    drawList->PushClipRect(canvasOrigin, canvasEnd, true);

    // We need to do vertical flip, of the render texture, so it is drawed correctly
    const Rectangle sourceRect{
        0.0f,
        0.0f,
        static_cast<float>(gamePreviewTexture.texture.width),
        -static_cast<float>(gamePreviewTexture.texture.height)
    };

    rlImGuiImageRect(&gamePreviewTexture.texture,
                     static_cast<int>(canvasSize.x),
                     static_cast<int>(canvasSize.y),
                     sourceRect);

    DrawGrid(drawList, canvasOrigin, canvasSize);

    if (waypoints != nullptr) {
        DrawWaypoints(drawList, canvasOrigin, *waypoints);
    }

    std::optional<Vector2> hoveredPosition;

    if (ImGui::IsItemHovered()) {
        const ImVec2 mousePosition = ImGui::GetIO().MousePos;

        hoveredPosition = ScreenToMapPosition(
            Vector2{mousePosition.x, mousePosition.y}, mapBounds);
    }

    if (hoveredPosition) {
        const ImVec2 mousePosition = ImGui::GetIO().MousePos;

        drawList->AddCircleFilled(mousePosition, 4.0f,
                                  IM_COL32(255, 255, 255, 230));

        char positionLabel[64]{};
        std::snprintf(positionLabel, sizeof(positionLabel), "Map: (%.1f, %.1f)",
                      hoveredPosition->x, hoveredPosition->y);

        drawList->AddText(ImVec2(canvasOrigin.x + 8.0f, canvasOrigin.y + 8.0f),
                          IM_COL32(20, 40, 20, 255), positionLabel);
    }

    if (isPlacingWaypoint) {
        drawList->AddText(ImVec2(canvasOrigin.x + 8.0f, canvasOrigin.y + 28.0f),
                          IM_COL32(20, 40, 20, 255), "Click to place waypoint");
    }

    std::optional<Vector2> clickedPosition;

    if (hoveredPosition && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
        clickedPosition = hoveredPosition;
    }

    drawList->PopClipRect();

    ImGui::EndChild();
    return clickedPosition;
}
} // namespace map_view
