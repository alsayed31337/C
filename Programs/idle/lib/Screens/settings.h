#ifndef SCREENS_SETTINGS_H_
#define SCREENS_SETTINGS_H_

#include "../theme.h"
#include "../files.h"
#include "generic.h"

#define NumberOfSettingsOptions 3

typedef struct
{
    int selectedOption;
    size_t musicIndex;
    float volume;
    Music currentMusic;
    FileList musicList;
    Theme theme;
} SettingsScreenInfo;

void UpdateSettingsScreen(GameScreen *currentScreen, SettingsScreenInfo *settingsInfo, SettingsScreenInfo *tempSettingsInfo, int *pickedOption);
void DrawSettingsScreen(SettingsScreenInfo *settingsInfo, int *pickedOption);


#endif // SCREENS_SETTINGS_H_