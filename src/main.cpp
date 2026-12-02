#include "raylib.h"

// ----- Window -----
const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;
const int TARGET_FPS = 60;

// ----- Camera -----
const Vector3 CAMERA_POSITION = { 0.0f, 10.0f, 12.0f };
const Vector3 CAMERA_TARGET = { 0.0f, 0.0f, 0.0f };
const float CAMERA_FOV = 45.0f;

// ----- Floor -----
const float FLOOR_SIZE = 20.0f;

// ----- Player -----
const float PLAYER_SIZE = 1.0f;
const float PLAYER_SPEED = 6.0f;

int main()
{
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Drop Day");
    SetTargetFPS(TARGET_FPS);

    Camera3D camera = {};
    camera.position = CAMERA_POSITION;
    camera.target = CAMERA_TARGET;
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = CAMERA_FOV;
    camera.projection = CAMERA_PERSPECTIVE;

    // ----- State -----
    Vector3 playerPosition = { 0.0f, PLAYER_SIZE / 2, 0.0f };

    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();

        if (IsKeyDown(KEY_RIGHT))
        {
            playerPosition.x += PLAYER_SPEED * deltaTime;
        }

        if (IsKeyDown(KEY_LEFT))
        {
            playerPosition.x -= PLAYER_SPEED * deltaTime;
        }

        if (IsKeyDown(KEY_UP))
        {
            playerPosition.z -= PLAYER_SPEED * deltaTime;
        }

        if (IsKeyDown(KEY_DOWN))
        {
            playerPosition.z += PLAYER_SPEED * deltaTime;
        }

        BeginDrawing();
        ClearBackground(BLACK);
        BeginMode3D(camera);
        DrawPlane({ 0.0f, 0.0f, 0.0f }, { FLOOR_SIZE, FLOOR_SIZE }, DARKGRAY);
        DrawCube(playerPosition, PLAYER_SIZE, PLAYER_SIZE, PLAYER_SIZE, PURPLE);
        EndMode3D();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}