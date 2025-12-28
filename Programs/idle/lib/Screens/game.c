#include <raylib.h>
#include <raymath.h>
#include <stdbool.h>
#include <stdlib.h>

#include "../../main.h"
#include "../inventory.h"
#include "game.h"

void UpdateGameScreen(GameScreen *currentScreen, Camera2D *camera, bool isInventoryEnabled, int *pickedOption)
{
    if (IsKeyPressed(KEY_ESCAPE)) {
        if (isInventoryEnabled) {
            isInventoryEnabled = false;
        } else {
            SwitchScreen(currentScreen, SCREEN_MENU, pickedOption);
        }
    }

    if (!isInventoryEnabled)
    {
        if (IsKeyPressed(KEY_I)) {
            isInventoryEnabled = true;
        }

        if (IsKeyPressed(KEY_EQUAL)) {
            float scaleFactor = 1.0f + (0.25f*fabsf(1.0f));
            camera->offset = (Vector2){ 0, 0 };
            camera->target = GetScreenToWorld2D((Vector2){ 0, 0 }, *camera);
            camera->zoom = Clamp(camera->zoom*scaleFactor, 0.125f, 2.5f);
        } else if (IsKeyPressed(KEY_MINUS)) {
            float scaleFactor = 1.0f + (0.25f*fabsf(-1.0f));
            scaleFactor = 1.0f/scaleFactor;
            camera->offset = (Vector2){ 0, 0 };
            camera->target = GetScreenToWorld2D((Vector2){ 0, 0 }, *camera);
            camera->zoom = Clamp(camera->zoom*scaleFactor, 0.125f, 2.5f);
        }

        if (IsKeyDown(KEY_DOWN)) {
            camera->target.y += MovementCalculation(camera->zoom);
        } else if (IsKeyDown(KEY_UP)) {
            camera->target.y -= MovementCalculation(camera->zoom);
        }

        if (IsKeyDown(KEY_LEFT)) {
            camera->target.x -= MovementCalculation(camera->zoom);
        } else if (IsKeyDown(KEY_RIGHT)) {
            camera->target.x += MovementCalculation(camera->zoom);
        }
        // if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        //     circles[circles_num] = GetScreenToWorld2D(GetMousePosition(), *camera);
        //     circles_num += 1;
        // }
    } else if (isInventoryEnabled) {

    }
}


void DrawGameScreen(Camera2D *camera, Theme *theme, bool isInventoryEnabled)
{
    BeginDrawing();
    ClearBackground(theme->background);
    if (isInventoryEnabled) {
        DrawInventory(NULL, 0);
    }
    BeginMode2D(*camera);
    DrawCircleV((Vector2){ GetScreenWidth()/2, GetScreenHeight()/2 }, 50, theme->storagebase);

    // for (int i = 0; i < circles_num; i++)
    // {
    //     DrawCircleV(circles[i], 50, theme->storagebase);
    // }
    
    EndMode2D();

    KeyboardHint(SCREEN_GAME, theme, camera);

    EndDrawing();
}
