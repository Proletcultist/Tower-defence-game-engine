#pragma once

namespace menu {
enum class Theme { Dark, Light };

struct MenuBarState {
    bool exitRequested = false;
    bool newRequested = false;
    bool openRequested = false;
    bool saveRequested = false;
};

void ApplyTheme(Theme theme);

MenuBarState DrawMenuBar(Theme &currentTheme, float &fontScale);
} // namespace menu
