#include "raylib.h"

// ----- Window -----
const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;
const int TARGET_FPS = 60;

int main()
{
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Window");
    SetTargetFPS(TARGET_FPS);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}