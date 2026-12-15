#pragma once

namespace menu {
enum class Theme { Dark, Light };

enum class MenuBarAction {
    NONE,
    EXIT,
    NEW,
    OPEN,
    SAVE,
};

void ApplyTheme(Theme theme);

MenuBarAction DrawMenuBar(Theme &currentTheme, float &fontScale);
} // namespace menu
