#include "editor/menu_bar.h"

#include "imgui.h"

#include <algorithm>
#include <cmath>

namespace menu {
void ApplyTheme(Theme theme) {
    if (theme == Theme::Light) {
        ImGui::StyleColorsLight();
    } else {
        ImGui::StyleColorsDark();
    }
}

MenuBarAction DrawMenuBar(Theme &currentTheme, float &fontScale) {
    MenuBarAction ret = MenuBarAction::NONE;

    if (!ImGui::BeginMainMenuBar()) {
        return ret;
    }

    const float verticalOffset = 2.5f * fontScale;
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() - verticalOffset);

    if (ImGui::BeginMenu("File")) {
        if (ImGui::MenuItem("New")) {
            ret = MenuBarAction::NEW;
        }
        if (ImGui::MenuItem("Open", "Ctrl+O")) {
            ret = MenuBarAction::OPEN;
        }
        if (ImGui::MenuItem("Save", "Ctrl+S")) {
            ret = MenuBarAction::SAVE;
        }

        ImGui::Separator();

        if (ImGui::MenuItem("Exit")) {
            ret = MenuBarAction::EXIT;
        }

        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Edit")) {
        ImGui::MenuItem("Undo", "Ctrl+Z", false, false);
        ImGui::MenuItem("Redo", "Ctrl+Y", false, false);
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("View")) {
        ImGui::MenuItem("Project");
        ImGui::MenuItem("Inspector");
        ImGui::MenuItem("Grid");
        ImGui::EndMenu();
    }

    if (ImGui::BeginMenu("Help")) {
        ImGui::MenuItem("About");
        ImGui::EndMenu();
    }

    const float buttonHeight = ImGui::GetFrameHeight();
    const float iconScale = buttonHeight / 20.0f;

    const float scaleButtonWidth = buttonHeight;
    const float themeButtonWidth = buttonHeight * 1.5f;
    const float buttonGap = ImGui::GetStyle().ItemSpacing.x;
    const float rightPadding = buttonGap;

    const float controlsWidth = scaleButtonWidth * 2.0f + themeButtonWidth +
                                buttonGap * 2.0f + rightPadding;

    ImGui::SameLine(ImGui::GetWindowWidth() - controlsWidth);

    if (ImGui::Button("-", ImVec2(scaleButtonWidth, buttonHeight))) {
        fontScale = std::max(0.8f, fontScale - 0.1f);
        ImGui::GetIO().FontGlobalScale = fontScale;
    }

    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("Decrease font size");
    }

    ImGui::SameLine(0.0f, buttonGap);

    if (ImGui::Button("+", ImVec2(scaleButtonWidth, buttonHeight))) {
        fontScale = std::min(1.5f, fontScale + 0.1f);
        ImGui::GetIO().FontGlobalScale = fontScale;
    }

    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("Increase font size");
    }

    ImGui::SameLine(0.0f, buttonGap);

    ImGui::InvisibleButton("ThemeToggle",
                           ImVec2(themeButtonWidth, buttonHeight));

    const bool themeChanged = ImGui::IsItemClicked();

    ImDrawList *drawList = ImGui::GetWindowDrawList();
    const ImVec2 buttonMin = ImGui::GetItemRectMin();
    const ImVec2 iconCenter(buttonMin.x + themeButtonWidth * 0.5f,
                            buttonMin.y + buttonHeight * 0.5f);
    const ImU32 iconColor = ImGui::GetColorU32(ImGuiCol_Text);

    if (currentTheme == Theme::Light) {
        drawList->AddCircleFilled(iconCenter, 7.0f * iconScale, iconColor, 32);

        drawList->AddCircleFilled(ImVec2(iconCenter.x + 4.0f * iconScale,
                                         iconCenter.y - 2.0f * iconScale),
                                  7.0f * iconScale,
                                  ImGui::GetColorU32(ImGuiCol_MenuBarBg));
    } else {
        drawList->AddCircleFilled(iconCenter, 4.0f * iconScale, iconColor, 32);

        for (int i = 0; i < 8; ++i) {
            const float angle = static_cast<float>(i) * 3.14159265f / 4.0f;

            drawList->AddLine(
                ImVec2(iconCenter.x + std::cos(angle) * 7.0f * iconScale,
                       iconCenter.y + std::sin(angle) * 7.0f * iconScale),
                ImVec2(iconCenter.x + std::cos(angle) * 9.0f * iconScale,
                       iconCenter.y + std::sin(angle) * 9.0f * iconScale),
                iconColor, 1.2f * iconScale);
        }
    }

    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip(currentTheme == Theme::Light
                              ? "Switch to dark theme"
                              : "Switch to light theme");
    }

    if (themeChanged) {
        currentTheme =
            currentTheme == Theme::Light ? Theme::Dark : Theme::Light;

        ApplyTheme(currentTheme);
        ImGui::GetStyle().ScaleAllSizes(fontScale);
    }

    ImGui::EndMainMenuBar();

    return ret;
}
} // namespace menu
