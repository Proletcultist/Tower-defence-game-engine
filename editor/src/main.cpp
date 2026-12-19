#include "ImGuiFileDialog.h"
#include "imgui.h"
#include "raylib.h"
#include "rlImGui.h"

#include "editor/hierarchy_panel.h"
#include "editor/hierarchy_view_model.h"
#include "editor/inspector_panel.h"
#include "editor/map_view.h"
#include "editor/menu_bar.h"
#include "editor/repository_mapping.h"
#include "libgamerepo/repository/repository.h"

#include <filesystem>
#include <iostream>
#include <optional>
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

    menu::Theme currentTheme = menu::Theme::Dark;
    menu::ApplyTheme(currentTheme);

    float fontScale = 1.15f;
    ImGui::GetIO().FontGlobalScale = fontScale;
    ImGui::GetStyle().ScaleAllSizes(fontScale);

    std::optional<hierarchy::HierarchyViewModel> hierarchyViewModel =
        std::nullopt;
    std::optional<entity::EntityId> pendingWaypointPathId;

    ImGuiFileDialog menuFileDialog;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(DARKGRAY);

        rlImGuiBegin();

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

        bool exitRequested = false;
        switch (menu::DrawMenuBar(currentTheme, fontScale)) {
        case menu::MenuBarAction::NONE: {
            break;
        }
        case menu::MenuBarAction::EXIT: {
            exitRequested = true;
            break;
        }
        case menu::MenuBarAction::NEW: {
            if (!menuFileDialog.isOpened()) {
                IGFD::FileDialogConfig config;
                config.path = ".";
                menuFileDialog.openDialog("ChooseNewProjectDir",
                                          "Choose Project Directory", NULL,
                                          config);
            }
            break;
        }
        case menu::MenuBarAction::OPEN: {
            if (!menuFileDialog.isOpened()) {
                IGFD::FileDialogConfig config;
                config.path = ".";
                menuFileDialog.openDialog("ChooseOpenProjectDir",
                                          "Choose Project Directory", NULL,
                                          config);
            }
            break;
        }
        case menu::MenuBarAction::SAVE: {
            if (!menuFileDialog.isOpened() && hierarchyViewModel) {
                IGFD::FileDialogConfig config;
                config.path = ".";
                menuFileDialog.openDialog("ChooseSaveProjectDir",
                                          "Choose Project Directory", NULL,
                                          config);
            }
            break;
        }
        }
        if (exitRequested) {
            break;
        }

        if (menuFileDialog.display("ChooseNewProjectDir")) {
            if (menuFileDialog.isOk()) {
                std::string filePath = menuFileDialog.getCurrentPath();
                std::filesystem::path root_path(filePath);

                auto expected_repo =
                    libgamerepo::repository::GameRepository::create(root_path);

                if (!expected_repo) {
                    // TODO: User frienly error output
                    std::cout << "FAIL" << std::endl;
                } else {
                    hierarchyViewModel =
                        repository_mapping::repoToHierarchy(*expected_repo);
                }
            }

            // close
            menuFileDialog.close();
        } else if (menuFileDialog.display("ChooseOpenProjectDir")) {
            if (menuFileDialog.isOk()) {
                std::string filePath = menuFileDialog.getCurrentPath();
                std::filesystem::path root_path(filePath);

                auto expected_repo =
                    libgamerepo::repository::GameRepository::read(root_path);

                if (!expected_repo) {
                    // TODO: User frienly error output
                    std::cout << "FAIL" << std::endl;
                } else {
                    hierarchyViewModel =
                        repository_mapping::repoToHierarchy(*expected_repo);
                }
            }

            // close
            menuFileDialog.close();
        } else if (menuFileDialog.display("ChooseSaveProjectDir")) {
            if (menuFileDialog.isOk() && hierarchyViewModel) {
                std::string filePath = menuFileDialog.getCurrentPath();
                std::filesystem::path root_path(filePath);

                auto expected_write =
                    repository_mapping::hierarchyToRepo(*hierarchyViewModel)
                        .write(root_path);
                if (!expected_write) {
                    // TODO: User frienly error output
                    std::cout << "FAIL" << std::endl;
                }
            }

            // close
            menuFileDialog.close();
        }

        if (hierarchyViewModel) {
            hierarchy::DrawHierarchyPanel(hierarchyWidth, panelHeight,
                                          *hierarchyViewModel);

            ImGui::SameLine(0.0f, spacing);

            const std::vector<std::pair<double, double>> *selectedWaypoints =
                nullptr;

            const auto &selection = hierarchyViewModel->GetSelected();

            if (selection) {
                hierarchy::HierarchyItem *selectedEntity =
                    hierarchyViewModel->FindEntity(selection->entityId);

                if (selectedEntity != nullptr) {
                    if (const auto *path =
                            std::get_if<entity::EnemyPathProperties>(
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
                                          *hierarchyViewModel,
                                          pendingWaypointPathId);

            if (clickedPosition && pendingWaypointPathId) {
                hierarchy::HierarchyItem *pathEntity =
                    hierarchyViewModel->FindEntity(*pendingWaypointPathId);

                if (pathEntity != nullptr) {
                    if (auto *path = std::get_if<entity::EnemyPathProperties>(
                            &pathEntity->properties)) {
                        path->waypoints.emplace_back(
                            static_cast<double>(clickedPosition->x),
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
