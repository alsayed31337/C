#ifndef SCREENS_GAME_H_
#define SCREENS_GAME_H_
#include <raylib.h>
#include <stdbool.h>

#include "../../main.h"
#include "generic.h"

void UpdateGameScreen(GameScreen *currentScreen, Camera2D *camera, bool isInventoryEnabled, int *pickedOption);
void DrawGameScreen(Camera2D *camera, Theme *theme, bool isInventoryEnabled);

#endif // SCREENS_GAME_H_