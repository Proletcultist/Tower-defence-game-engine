#include <chrono>
#include <exception>
#include <filesystem>
#include <future>
#include <optional>
#include <string>

#include "engine/project_folder.h"
#include "raylib.h"

int main() {
  InitWindow(800, 450, "Tower Defence Engine");
  if (!IsWindowReady()) {
    return 1;
  }
  SetTargetFPS(60);

  const Rectangle openButton{20.0f, 20.0f, 220.0f, 45.0f};
  std::future<std::optional<std::filesystem::path>> folderDialog;
  std::filesystem::path projectDirectory;
  std::string message;
  bool hasError = false;

  while (true) {
    if (WindowShouldClose() && !folderDialog.valid()) {
      break;
    }

    if (folderDialog.valid() &&
        folderDialog.wait_for(std::chrono::seconds(0)) ==
            std::future_status::ready) {
      try {
        const auto folder = folderDialog.get();
        if (folder) {
          projectDirectory = *folder;
          const auto title = "Tower Defence Engine - " + projectDirectory.string();
          SetWindowTitle(title.c_str());
          message = "Project opened.";
        } else {
          message = "Folder selection cancelled.";
        }
      } catch (const std::exception &error) {
        message = "Error: " + std::string(error.what());
        hasError = true;
      }
    }

    const bool hovered = CheckCollisionPointRec(GetMousePosition(), openButton);
    if (!folderDialog.valid() && hovered &&
        IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
      message.clear();
      hasError = false;
      folderDialog =
          std::async(std::launch::async, project_folder::SelectProjectFolder);
    }

    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawRectangleRec(openButton,
                     !folderDialog.valid() && hovered ? SKYBLUE : LIGHTGRAY);
    DrawText(folderDialog.valid() ? "Choosing folder..." : "Open Folder",
             static_cast<int>(openButton.x) + 12,
             static_cast<int>(openButton.y) + 13, 20, DARKGRAY);
    DrawText(message.c_str(), 20, 120, 20, hasError ? RED : DARKGRAY);
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
