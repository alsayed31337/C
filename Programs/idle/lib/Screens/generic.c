#include "generic.h"
#include "../theme.h"

void SwitchScreen(GameScreen *currentScreen, GameScreen newScreen, int *pickedOption) {
    switch (newScreen)
    {
    case SCREEN_MENU:
        break;
    case SCREEN_GAME:
        break;
    case SCREEN_SETTINGS:
        pickedOption = 0;
        break;
    default:
        break;
    }
    *currentScreen = newScreen;
}


void KeyboardHint(GameScreen currentScreen, Theme *theme, Camera2D *camera) {
    switch (currentScreen)
    {
    case SCREEN_MENU:
        float middleScreenWidth = (GetScreenWidth()/2.0f);
        float middleScreenHeight = (GetScreenHeight()/2.0f);
        DrawText("Press ENTER to start", middleScreenWidth-100, middleScreenHeight-240, 20, theme->text);
        DrawText("Press S for Settings", middleScreenWidth-100, middleScreenHeight-200, 20, theme->text);
        DrawText("Press ESC to Exit", middleScreenWidth-100, middleScreenHeight-160, 20, theme->text);
        break;
    case SCREEN_GAME:
        DrawText("Press ESC to return to menu", 10, 40, 20, theme->text);
        DrawText("Use arrow keys to move camera", 10, 10, 20, theme->text);
        DrawText("Use shift to double the speed", 10, 70, 20, theme->text);
        DrawText("Press '=' or '-' to zoom in and out", 10, 100, 20, theme->text);
        DrawText("Press I to open inventory", 10, 130, 20, theme->text);
        break;
    case SCREEN_SETTINGS:
        DrawText("Press ESC to go back", 10, 10, 20, theme->text);
        DrawText("Press A to apply settings", 10, 40, 20, theme->text);
        DrawText("Use UP/DOWN to scroll through settings", 10, 70, 20, theme->text);
        DrawText("Use LEFT/RIGHT to adjust settings", 10, 100, 20, theme->text);
        break;
    default:
        break;
    }
}


int MovementCalculation(float zoom) {
    int movement = 4;
    if (0.5f >= zoom) movement *= (zoom * 12);
    if (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)) movement *= 3;
    return movement;
}