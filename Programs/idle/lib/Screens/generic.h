#ifndef SCREENS_GENERIC_H_
#define SCREENS_GENERIC_H_
#include "generic.h"
#include "../theme.h"

typedef enum GameScreen { SCREEN_MENU = 0, SCREEN_SETTINGS, SCREEN_GAME } GameScreen;

void SwitchScreen(GameScreen *currentScreen, GameScreen newScreen, int *pickedOption);
void KeyboardHint(GameScreen currentScreen, Theme *theme, Camera2D *camera);
int MovementCalculation(float zoom);

#endif // SCREENS_GENERIC_H_