#include <string.h>
#include "theme.h"


Theme GetLightTheme(void) {
    Factories factories = {
        .Level1 = BLUE,
        .Level2 = GREEN,
        .Level3 = PURPLE
    };

    Theme theme = {
        .name = "Light",
        .background = RAYWHITE,
        .text = DARKGRAY,
        .factories = factories,
        .storagebase = RED,
        .selectedTextBackground = BLUE,
        .title = DARKBROWN
    };
    return theme;
}

Theme GetDarkTheme(void) {
    Factories factories = {
        .Level1 = BLUE,
        .Level2 = GREEN,
        .Level3 = PURPLE
    };

    Theme theme = {
        .name = "Dark",
        .background = DARKGRAY,
        .text = RAYWHITE,
        .factories = factories,
        .storagebase = RED,
        .selectedTextBackground = DARKBLUE,
        .title = WHITE
    };
    return theme;
}

Theme GetTheme(char *themeName) {
    if (strcmp(themeName, "Light") == 0) return GetLightTheme();
    return GetDarkTheme();
}

void SwitchTheme(Theme *currentTheme) {
    if (strcmp(currentTheme->name, "Light") == 0) {
        *currentTheme = GetDarkTheme();
    } else {
        *currentTheme = GetLightTheme();
    }
}