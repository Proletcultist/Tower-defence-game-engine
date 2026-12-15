#include "imgui.h"
#include "raylib.h"
#include "rlImGui.h"
#include "ImGuiFileDialog.h"

#include "editor/hierarchy_panel.h"
#include "editor/hierarchy_view_model.h"
#include "editor/inspector_panel.h"
#include "editor/map_view.h"
#include "editor/menu_bar.h"
#include "editor/repository_mapping.h"
#include "libgamerepo/repository/repository.h"

#include <optional>
#include <filesystem>
#include <iostream>
#include <variant>

int main() {
    constexpr int screenWidth = 1280;
    constexpr int screenHeight = 800;

    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(screenWidth, screenHeight, "Tower Defence Level Editor");

  if (!IsWindowReady()) {
    return 1;
  }

  SetTargetFPS(144);
  rlImGuiSetup(true);

  menu::MenuBarState menuBarState;

  menu::Theme currentTheme = menu::Theme::Dark;
  menu::ApplyTheme(currentTheme);

  float fontScale = 1.15f;
  ImGui::GetIO().FontGlobalScale = fontScale;
  ImGui::GetStyle().ScaleAllSizes(fontScale);

  std::optional<hierarchy::HierarchyViewModel> hierarchyViewModel = std::nullopt;
  std::optional<entity::EntityId> pendingWaypointPathId;

  while (!WindowShouldClose() && !menuBarState.exitRequested) {
    BeginDrawing();
    ClearBackground(DARKGRAY);

    rlImGuiBegin();

    menuBarState = menu::DrawMenuBar(currentTheme, fontScale);

    ImGui::SetNextWindowPos(ImVec2(0.0f, 20.0f));
    ImGui::SetNextWindowSize(
        ImVec2(static_cast<float>(GetScreenWidth()),
               static_cast<float>(GetScreenHeight() - 20)));

    ImGui::Begin("Editor", nullptr,
                 ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse |
                     ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);

    const ImVec2 availableSize = ImGui::GetContentRegionAvail();

    constexpr float hierarchyWidth = 320.0f;
    constexpr float inspectorWidth = 300.0f;
    constexpr float spacing = 8.0f;

    const float mapWidth =
        availableSize.x - hierarchyWidth - inspectorWidth - spacing * 2.0f;

    const float panelHeight = availableSize.y;

    if (menuBarState.newRequested) {
        IGFD::FileDialogConfig config;
        config.path = ".";
        ImGuiFileDialog::Instance()->openDialog("ChooseProjectDir", "Choose Project Directory", NULL, config);
    }
    if (ImGuiFileDialog::Instance()->display("ChooseProjectDir")) {
        if (ImGuiFileDialog::Instance()->isOk()) {
            std::string filePath = ImGuiFileDialog::Instance()->getCurrentPath();
            std::filesystem::path root_path(filePath);

            auto expected_repo = libgamerepo::repository::GameRepository::create(root_path);

            if (!expected_repo) {
                // TODO: User frienly error output
                std::cout << "FAIL" << std::endl;
            } else {
                hierarchyViewModel = repository_mapping::repoToHierarchy(std::move(*expected_repo));
            }
        }

        // close
        ImGuiFileDialog::Instance()->close();
    }

    if (hierarchyViewModel) {
        hierarchy::DrawHierarchyPanel(hierarchyWidth, panelHeight,
                                      *hierarchyViewModel);

        ImGui::SameLine(0.0f, spacing);

        const std::vector<std::pair<double, double>> *selectedWaypoints = nullptr;

        const auto &selection = hierarchyViewModel->GetSelected();

        if (selection) {
          hierarchy::HierarchyItem *selectedEntity =
              hierarchyViewModel->FindEntity(selection->entityId);

          if (selectedEntity != nullptr) {
            if (const auto *path = std::get_if<entity::EnemyPathProperties>(
                    &selectedEntity->properties)) {
              selectedWaypoints = &path->waypoints;
            }
          }
        }
        const std::optional<Vector2> clickedPosition =
            map_view::DrawMapView(mapWidth, panelHeight, selectedWaypoints,
                                  pendingWaypointPathId.has_value());

        ImGui::SameLine(0.0f, spacing);

        inspector::DrawInspectorPanel(inspectorWidth, panelHeight,
                                      *hierarchyViewModel, pendingWaypointPathId);

        if (clickedPosition && pendingWaypointPathId) {
          hierarchy::HierarchyItem *pathEntity =
              hierarchyViewModel->FindEntity(*pendingWaypointPathId);

          if (pathEntity != nullptr) {
            if (auto *path = std::get_if<entity::EnemyPathProperties>(
                    &pathEntity->properties)) {
              path->waypoints.emplace_back(static_cast<double>(clickedPosition->x),
                                           static_cast<double>(clickedPosition->y));
            }
          }

          pendingWaypointPathId.reset();
        }
    }


    ImGui::End();

    rlImGuiEnd();
    EndDrawing();
  }

  rlImGuiShutdown();
  CloseWindow();

  return 0;
}
