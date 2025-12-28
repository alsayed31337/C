#include "menu.h"

void UpdateMenuScreen(GameScreen *currentScreen, int *pickedOption)
{
    if (IsKeyPressed(KEY_ENTER)) {
        SwitchScreen(currentScreen, SCREEN_GAME, pickedOption);
    }
    if (IsKeyPressed(KEY_S)) {
        SwitchScreen(currentScreen, SCREEN_SETTINGS, pickedOption);
    }
}


void DrawMenuScreen(Theme *theme)
{
    BeginDrawing();
    ClearBackground(theme->background);
    DrawText("MAIN MENU", (GetScreenWidth()/2.0f)-100, (GetScreenHeight()/2.0f)-300, 40, theme->title);

    KeyboardHint(SCREEN_MENU, theme, NULL);

    EndDrawing();
}