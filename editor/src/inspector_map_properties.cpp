#include "editor/inspector_map_properties.h"

#include "editor/inspector_reference_widgets.h"

#include "ImGuiFileDialog.h"
#include "imgui.h"

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace inspector::map_properties {
namespace {
void DrawTiles(std::vector<std::vector<std::optional<entity::EntityId>>> &tiles,
               uint32_t height, uint32_t width, entity::EntityId backgroundId,
               hierarchy::HierarchyViewModel &viewModel) {
    tiles.resize(height);

    for (auto &row : tiles) {
        row.resize(width);
    }

    if (!ImGui::TreeNode("Tiles")) {
        return;
    }

    for (std::size_t row = 0; row < tiles.size(); ++row) {
        ImGui::PushID(static_cast<int>(row));

        const std::string rowLabel = "Row " + std::to_string(row + 1);

        if (ImGui::TreeNode(rowLabel.c_str())) {
            for (std::size_t column = 0; column < tiles[row].size(); ++column) {
                ImGui::PushID(static_cast<int>(column));

                const std::optional<entity::EntityId> previousTextureId =
                    tiles[row][column];

                if (widgets::DrawEntityReference("Texture", tiles[row][column],
                                                 entity::EntityType::Texture,
                                                 viewModel)) {
                    viewModel.SyncGameMapBackgroundTileTexture(
                        backgroundId, previousTextureId, tiles[row][column]);
                }

                ImGui::PopID();
            }

            ImGui::TreePop();
        }

        ImGui::PopID();
    }

    ImGui::TreePop();
}
} // namespace

void DrawGameMapBackgroundProperties(
    entity::GameMapBackgroundProperties &properties,
    entity::EntityId backgroundId, hierarchy::HierarchyViewModel &viewModel) {
    widgets::DrawDouble("Cell size", properties.cellSize);
    widgets::DrawUnsigned("Height", properties.height);
    widgets::DrawUnsigned("Width", properties.width);

    DrawTiles(properties.tiles, properties.height, properties.width,
              backgroundId, viewModel);
}

void DrawGameMapProperties(entity::GameMapProperties &properties,
                           const hierarchy::HierarchyViewModel &viewModel) {
    widgets::DrawEntityReference("Background", properties.background,
                                 entity::EntityType::GameMapBackground,
                                 viewModel);

    widgets::DrawEntityReferenceList("Spots", properties.spots,
                                     entity::EntityType::TowerSpot, viewModel);

    widgets::DrawEntityReferenceList("Paths", properties.paths,
                                     entity::EntityType::EnemyPath, viewModel);
}

void DrawTextureProperties(entity::TextureProperties &properties,
                           entity::EntityId textureId,
                           std::optional<entity::EntityId> &pendingTextureId) {
    if (properties.image) {
        ImGui::TextUnformatted("Image loaded");
    } else {
        ImGui::TextUnformatted("No image");
    }

    if (ImGui::Button("Load file")) {
        if (!ImGuiFileDialog::Instance()->isOpened()) {
            IGFD::FileDialogConfig config;
            config.path = ".";
            ImGuiFileDialog::Instance()->openDialog(
                "ChooseImageFile", "Choose image file", ".png,.jpg,.jpeg,.bmp",
                config);
            pendingTextureId = textureId;
        }
    }
}

void DrawLevelProperties(entity::LevelProperties &properties,
                         const hierarchy::HierarchyViewModel &viewModel) {
    widgets::DrawUnsigned("InitialPlayerMoney", properties.initialPlayerMoney);
    widgets::DrawUnsigned("InitialPlayerHPs", properties.initialPlayerHPs);

    widgets::DrawEntityReference("GameMap", properties.gameMap,
                                 entity::EntityType::GameMap, viewModel);

    widgets::DrawEntityReferenceList("Abilities", properties.abilities,
                                     entity::EntityType::Ability, viewModel);

    widgets::DrawEntityReferenceList("Waves", properties.waves,
                                     entity::EntityType::EnemyWave, viewModel);
}

void DrawEnemyPathProperties(
    entity::EnemyPathProperties &properties, entity::EntityId pathId,
    std::optional<entity::EntityId> &pendingWaypointPathId) {
    widgets::DrawWaypoints(properties.waypoints, pathId, pendingWaypointPathId);
}
} // namespace inspector::map_properties
