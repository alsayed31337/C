#include <string.h>

#include "settings.h"

void UpdateSettingsScreen(GameScreen *currentScreen, SettingsScreenInfo *settingsInfo, SettingsScreenInfo *tempSettingsInfo, int* pickedOption)
{
    if (IsKeyPressed(KEY_ESCAPE)) {
        if (strcmp(settingsInfo->theme.name, tempSettingsInfo->theme.name) != 0) {
            tempSettingsInfo->theme = settingsInfo->theme;
        }
        if (settingsInfo->musicIndex != tempSettingsInfo->musicIndex) {
            tempSettingsInfo->musicIndex = settingsInfo->musicIndex;
        }
        if (settingsInfo->volume != tempSettingsInfo->volume) {
            tempSettingsInfo->volume = settingsInfo->volume;
        }
        SwitchScreen(currentScreen, SCREEN_MENU, pickedOption);
    }

    if (IsKeyPressed(KEY_DOWN) && *pickedOption != NumberOfSettingsOptions - 1) {
        *pickedOption += 1;
    }
    if (IsKeyPressed(KEY_UP) && *pickedOption != 0) {
        *pickedOption -= 1;
    }

    if (IsKeyDown(KEY_RIGHT)) {
        if (*pickedOption == 0) {
            tempSettingsInfo->volume += 0.01f;
            if (tempSettingsInfo->volume > 1.0f) tempSettingsInfo->volume = 1.0f;
        }
    }
    if (IsKeyDown(KEY_LEFT)) {
        if (*pickedOption == 0) {
            tempSettingsInfo->volume -= 0.01f;
            if (tempSettingsInfo->volume < 0.0f) tempSettingsInfo->volume = 0.0f;
        }
    }

    if (IsKeyPressed(KEY_LEFT)) {
        if (*pickedOption == 1) {
            if (0 >= tempSettingsInfo->musicIndex) {
                tempSettingsInfo->musicIndex = tempSettingsInfo->musicList.size - 1;
            } else {
                tempSettingsInfo->musicIndex -= 1;
            }
        } else if (*pickedOption == 2) {
            SwitchTheme(&tempSettingsInfo->theme);
        }
    }
    if (IsKeyPressed(KEY_RIGHT)) {
        if (*pickedOption == 1) {
            if (tempSettingsInfo->musicIndex >= tempSettingsInfo->musicList.size - 1) {
                tempSettingsInfo->musicIndex = 0;
            } else {
                tempSettingsInfo->musicIndex += 1;
            }
        } else if (*pickedOption == 2) {
            SwitchTheme(&tempSettingsInfo->theme);
        }
    }

    if (IsKeyPressed(KEY_A)) {
        // TODO: Save to .env file
        if (settingsInfo->musicIndex != tempSettingsInfo->musicIndex) {
            settingsInfo->musicIndex = tempSettingsInfo->musicIndex;
            settingsInfo->currentMusic = LoadMusicStream(settingsInfo->musicList.files[settingsInfo->musicIndex]);
            SetMusicVolume(settingsInfo->currentMusic, settingsInfo->volume);
            PlayMusicStream(settingsInfo->currentMusic);
        }
        if (settingsInfo->volume != tempSettingsInfo->volume) {
            settingsInfo->volume = tempSettingsInfo->volume;
            SetMusicVolume(settingsInfo->currentMusic, settingsInfo->volume);
        }
        if (strcmp(settingsInfo->theme.name, tempSettingsInfo->theme.name) != 0) {
            settingsInfo->theme = tempSettingsInfo->theme;
        }
    }
}


void DrawSettingsScreen(SettingsScreenInfo *settingsInfo, int* pickedOption)
{
    BeginDrawing();
    ClearBackground(settingsInfo->theme.background);
    DrawText("SETTINGS", (GetScreenWidth()/2.0f)-(100), (GetScreenHeight()/2.0f)-300, 40, settingsInfo->theme.title);

    KeyboardHint(SCREEN_SETTINGS, &settingsInfo->theme, NULL);
    
    if (*pickedOption == 0) {
        DrawRectangle((GetScreenWidth()/2.0f)-(400) - 5, (GetScreenHeight()/2.0f)-(250-(40**pickedOption)) - 5, MeasureText(TextFormat("Volume: %.2f", settingsInfo->volume), 30) + 10, 30 + 10, settingsInfo->theme.selectedTextBackground);
    } else if (*pickedOption == 1) {
        DrawRectangle((GetScreenWidth()/2.0f)-(400) - 5, (GetScreenHeight()/2.0f)-(250-(40**pickedOption)) - 5, MeasureText(TextFormat("Now playing: MP3 file %s", settingsInfo->musicList.files[settingsInfo->musicIndex]), 30) + 10, 30 + 10, settingsInfo->theme.selectedTextBackground);
    } else if (*pickedOption == 2) {
        DrawRectangle((GetScreenWidth()/2.0f)-(400) - 5, (GetScreenHeight()/2.0f)-(250-(40**pickedOption)) - 5, MeasureText(TextFormat("Color Theme: %s", settingsInfo->theme.name), 30) + 10, 30 + 10, settingsInfo->theme.selectedTextBackground);
    }


    DrawText(TextFormat("Volume: %.2f", settingsInfo->volume), (GetScreenWidth()/2.0f)-(400), (GetScreenHeight()/2.0f)-250, 30, settingsInfo->theme.text);
    DrawText(TextFormat("Now playing: MP3 file %s", settingsInfo->musicList.files[settingsInfo->musicIndex]), (GetScreenWidth()/2.0f)-(400), (GetScreenHeight()/2.0f)-210, 30, settingsInfo->theme.text);
    DrawText(TextFormat("Color Theme: %s", settingsInfo->theme.name), (GetScreenWidth()/2.0f)-(400), (GetScreenHeight()/2.0f)-170, 30, settingsInfo->theme.text);


    EndDrawing();
}

void GetMusics() {
    
}
