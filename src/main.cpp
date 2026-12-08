
#include "raylib.h"
#include "game/Game.h"

int main()
{
    const int screenWidth = 540;
    const int screenHeight = 960;

    InitWindow(screenWidth, screenHeight, "NEON DRIVE");

    SetTargetFPS(60);
    SetExitKey(KEY_NULL);

    Game game;

    while (!WindowShouldClose() && !game.shouldQuit)
    {
        float dt = GetFrameTime();

        game.update(dt);

        BeginDrawing();

        ClearBackground(DARKGRAY);
        game.draw();

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
