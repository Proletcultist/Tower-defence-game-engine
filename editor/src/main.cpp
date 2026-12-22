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

#include <sstream>
#include <expected>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <optional>
#include <variant>

static std::expected<std::vector<uint8_t>, std::string>
readFile(const std::filesystem::path path) {
    if (!std::filesystem::is_regular_file(path)) {
        return std::unexpected("Not a regular file " + path.string());
    }

    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file) {
        return std::unexpected("Failed to open file " + path.string());
    }

    const std::streamsize size = file.tellg();
    if (size < 0) {
        return std::unexpected("Failed to determine file size " +
                               path.string());
    }

    std::vector<uint8_t> buffer(static_cast<size_t>(size));

    file.seekg(0, std::ios::beg);
    if (size > 0 && !file.read(reinterpret_cast<char *>(buffer.data()), size)) {
        return std::unexpected("Failed to read file " + path.string());
    }

    return buffer;
}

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

    menu::Theme currentTheme = menu::Theme::Light;
    menu::ApplyTheme(currentTheme);

    float fontScale = 1.5f;
    ImGui::GetIO().FontGlobalScale = fontScale;
    ImGui::GetStyle().ScaleAllSizes(fontScale);

    std::optional<hierarchy::HierarchyViewModel> hierarchyViewModel =
        std::nullopt;
    std::optional<entity::EntityId> pendingWaypointPathId;
    std::optional<entity::EntityId>
        pendingTextureId; // Texture entity waiting for image

    std::optional<std::string> errorMessage;

    // Some default size that will be changed once we now the actual size of the window
    int desiredMapWidth = 800;
    int desiredMapHeight = 600;
    RenderTexture2D mapPreviewTarget = LoadRenderTexture(desiredMapWidth, desiredMapHeight);

    while (!WindowShouldClose()) {
        // Resize the render texture
        if (desiredMapWidth > 0 && desiredMapHeight > 0 &&
            (mapPreviewTarget.texture.width != desiredMapWidth ||
             mapPreviewTarget.texture.height != desiredMapHeight)) {
            UnloadRenderTexture(mapPreviewTarget);
            mapPreviewTarget = LoadRenderTexture(desiredMapWidth, desiredMapHeight);
        }
        if (hierarchyViewModel) {
            map_view::DrawGamePreview(mapPreviewTarget, *hierarchyViewModel);
        }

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
            if (!ImGuiFileDialog::Instance()->isOpened()) {
                IGFD::FileDialogConfig config;
                config.path = ".";
                ImGuiFileDialog::Instance()->openDialog(
                    "ChooseNewProjectDir", "Choose Project Directory", NULL,
                    config);
            }
            break;
        }
        case menu::MenuBarAction::OPEN: {
            if (!ImGuiFileDialog::Instance()->isOpened()) {
                IGFD::FileDialogConfig config;
                config.path = ".";
                ImGuiFileDialog::Instance()->openDialog(
                    "ChooseOpenProjectDir", "Choose Project Directory", NULL,
                    config);
            }
            break;
        }
        case menu::MenuBarAction::SAVE: {
            if (!ImGuiFileDialog::Instance()->isOpened() &&
                hierarchyViewModel) {
                IGFD::FileDialogConfig config;
                config.path = ".";
                ImGuiFileDialog::Instance()->openDialog(
                    "ChooseSaveProjectDir", "Choose Project Directory", NULL,
                    config);
            }
            break;
        }
        }
        if (exitRequested) {
            break;
        }

        if (ImGuiFileDialog::Instance()->display("ChooseNewProjectDir")) {
            if (ImGuiFileDialog::Instance()->isOk()) {
                std::string filePath =
                    ImGuiFileDialog::Instance()->getCurrentPath();
                std::filesystem::path root_path(filePath);

                auto expected_repo =
                    libgamerepo::repository::GameRepository::create(root_path);

                if (!expected_repo) {
                    std::ostringstream oss;
                    oss << expected_repo.error();
                    errorMessage = std::move(oss).str();
                    ImGui::OpenPopup("Error");
                } else {
                    hierarchyViewModel =
                        repository_mapping::repoToHierarchy(*expected_repo);
                }
            }

            // close
            ImGuiFileDialog::Instance()->close();
        } else if (ImGuiFileDialog::Instance()->display(
                       "ChooseOpenProjectDir")) {
            if (ImGuiFileDialog::Instance()->isOk()) {
                std::string filePath =
                    ImGuiFileDialog::Instance()->getCurrentPath();
                std::filesystem::path root_path(filePath);

                auto expected_repo =
                    libgamerepo::repository::GameRepository::read(root_path);

                if (!expected_repo) {
                    std::ostringstream oss;
                    oss << expected_repo.error();
                    errorMessage = std::move(oss).str();
                    ImGui::OpenPopup("Error");
                } else {
                    hierarchyViewModel =
                        repository_mapping::repoToHierarchy(*expected_repo);
                }
            }

            // close
            ImGuiFileDialog::Instance()->close();
        } else if (ImGuiFileDialog::Instance()->display(
                       "ChooseSaveProjectDir")) {
            if (ImGuiFileDialog::Instance()->isOk() && hierarchyViewModel) {
                std::string filePath =
                    ImGuiFileDialog::Instance()->getCurrentPath();
                std::filesystem::path root_path(filePath);

                auto expected_write =
                    repository_mapping::hierarchyToRepo(*hierarchyViewModel)
                        .write(root_path);
                if (!expected_write) {
                    std::ostringstream oss;
                    oss << expected_write.error();
                    errorMessage = std::move(oss).str();
                    ImGui::OpenPopup("Error");
                }
            }

            // close
            ImGuiFileDialog::Instance()->close();
        } else if (ImGuiFileDialog::Instance()->display("ChooseImageFile")) {
            if (ImGuiFileDialog::Instance()->isOk()) {
                std::string filePath =
                    ImGuiFileDialog::Instance()->getFilePathName();
                std::filesystem::path image_path(filePath);

                if (pendingTextureId) {
                    hierarchy::HierarchyItem *textureEntity =
                        hierarchyViewModel->FindEntity(*pendingTextureId);

                    if (textureEntity != nullptr) {
                        if (auto *texture =
                                std::get_if<entity::TextureProperties>(
                                    &textureEntity->properties)) {
                            auto expected_bytes = readFile(image_path);
                            if (!expected_bytes) {
                                std::ostringstream oss;
                                oss << expected_bytes.error();
                                errorMessage = std::move(oss).str();
                                ImGui::OpenPopup("Error");
                            } else {
                                texture->image = entity::ImageData{
                                    image_path.extension(),
                                    std::move(*expected_bytes)};
                            }
                        }
                    }
                }
            }

            pendingTextureId.reset();
            // close
            ImGuiFileDialog::Instance()->close();
        }

        if (ImGui::BeginPopupModal("Error", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "An error occurred:");
            ImGui::Separator();
            
            if (errorMessage) {
                ImGui::TextUnformatted(errorMessage->c_str());
            }

            ImGui::Spacing();

            float button_width = 120.0f;
            float avail = ImGui::GetContentRegionAvail().x;
            ImGui::SetCursorPosX((avail - button_width) * 0.5f + ImGui::GetCursorPosX());

            if (ImGui::Button("OK", ImVec2(button_width, 0)) || ImGui::IsKeyPressed(ImGuiKey_Enter)) {
                errorMessage.reset();
                ImGui::CloseCurrentPopup();
            }
            
            ImGui::EndPopup();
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

            // Change desired map width and height accroding to actual size (will be applied on the next frame
            desiredMapWidth = static_cast<int>(mapWidth);
            desiredMapHeight = static_cast<int>(panelHeight);

            const std::optional<Vector2> clickedPosition =
                map_view::DrawMapView(mapWidth, panelHeight, 
                                      mapPreviewTarget,
                                      selectedWaypoints,
                                      pendingWaypointPathId.has_value());

            ImGui::SameLine(0.0f, spacing);

            inspector::DrawInspectorPanel(
                inspectorWidth, panelHeight, *hierarchyViewModel,
                pendingWaypointPathId, pendingTextureId);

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
