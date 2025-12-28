#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main.h"
#include "lib/files.h"
#include "lib/hash_table.h"
#include "lib/config.h"
#include "lib/theme.h"
#include "lib/inventory.h"
#include "lib/shop.h"
#include "lib/game_mode.h"
#include "lib/Screens/generic.h"
#include "lib/Screens/game.h"
#include "lib/Screens/settings.h"
#include "lib/Screens/menu.h"

Vector2* circles;
int circles_num = 0;
bool isInventoryEnabled = 0;
int main(void) {
    int pickedOption = 0;
    circles = malloc(5 * sizeof(Vector2));
    hash_table *config = GetConfig(); // TODO: Read again after settings apply
    InitAudioDevice();

    FileList fmusicList = GetFiles("./static/music/", ".mp3");
    FileList smusicList = GetFiles("./static/music/", ".ogg");
    
    SettingsScreenInfo settingsInfo = {
        .musicList = CombineFilesLists(&fmusicList, &smusicList),
        .musicIndex = 0,
        .theme = GetTheme((char*)ht_get(config, "Theme")),
        .volume = atof((char*)ht_get(config, "Volume")),
        .selectedOption = 0,
    };
    settingsInfo.currentMusic = LoadMusicStream(settingsInfo.musicList.files[0]);

    SettingsScreenInfo tempSettingsInfo = settingsInfo;

    free(fmusicList.files);
    fmusicList.files = NULL;

    free(smusicList.files);
    smusicList.files = NULL;

    int screenWidth = GetMonitorWidth(0);
    int screenHeight = GetMonitorHeight(0);
    InitWindow(screenWidth, screenHeight, "Simptory");

    SetupWindow();

    Camera2D camera = { 0 };
    camera.target = (Vector2){ 0.0f, 0.0f };
    camera.offset = (Vector2){ screenWidth, screenHeight };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    GameScreen currentScreen = SCREEN_MENU;
    SetMusicVolume(settingsInfo.currentMusic, settingsInfo.volume);
    PlayMusicStream(settingsInfo.currentMusic);
    while (!WindowShouldClose()) {
        UpdateMusicStream(settingsInfo.currentMusic);
        if (currentScreen == SCREEN_MENU && IsKeyPressed(KEY_ESCAPE))
        {
            break;
        }

        switch (currentScreen)
        {
            case SCREEN_MENU:
                UpdateMenuScreen(&currentScreen, &pickedOption);
                DrawMenuScreen(&settingsInfo.theme);
                break;
            case SCREEN_SETTINGS:
                UpdateSettingsScreen(&currentScreen, &settingsInfo, &tempSettingsInfo, &pickedOption);
                DrawSettingsScreen(&tempSettingsInfo, &pickedOption);
                break;
            case SCREEN_GAME:
                UpdateGameScreen(&currentScreen, &camera, false, &pickedOption);
                DrawGameScreen(&camera, &settingsInfo.theme, false);
                break;
        }
    }

    UnloadMusicStream(settingsInfo.currentMusic);
    CloseAudioDevice();
    CloseWindow();

    return 0;
}


void SetupWindow() {
    SetWindowState(FLAG_WINDOW_UNDECORATED);
    SetWindowPosition(0, 0);
    SetTargetFPS(60);
    SetExitKey(0);
    HideCursor();
}