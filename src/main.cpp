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
const float PLAYER_LIMIT = FLOOR_SIZE / 2 - PLAYER_SIZE / 2;

// ----- Box -----
const float BOX_SIZE = 0.8f;
const float BOX_START_HEIGHT = 12.0f;
const float BOX_FALL_SPEED = 5.0f;
const int BOX_RANGE = 8;

void MovePlayer(Vector3& position, float deltaTime)
{
    if (IsKeyDown(KEY_RIGHT))
    {
        position.x += PLAYER_SPEED * deltaTime;
    }

    if (IsKeyDown(KEY_LEFT))
    {
        position.x -= PLAYER_SPEED * deltaTime;
    }

    if (IsKeyDown(KEY_UP))
    {
        position.z -= PLAYER_SPEED * deltaTime;
    }

    if (IsKeyDown(KEY_DOWN))
    {
        position.z += PLAYER_SPEED * deltaTime;
    }

    if (position.x > PLAYER_LIMIT)
    {
        position.x = PLAYER_LIMIT;
    }

    if (position.x < -PLAYER_LIMIT)
    {
        position.x = -PLAYER_LIMIT;
    }

    if (position.z > PLAYER_LIMIT)
    {
        position.z = PLAYER_LIMIT;
    }

    if (position.z < -PLAYER_LIMIT)
    {
        position.z = -PLAYER_LIMIT;
    }
}

void ResetBox(Vector3& position)
{
    position.x = (float)GetRandomValue(-BOX_RANGE, BOX_RANGE);
    position.y = BOX_START_HEIGHT;
    position.z = (float)GetRandomValue(-BOX_RANGE, BOX_RANGE);
}

void UpdateBox(Vector3& position, float deltaTime)
{
    position.y -= BOX_FALL_SPEED * deltaTime;

    if (position.y < BOX_SIZE / 2)
    {
        ResetBox(position);
    }
}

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
    Vector3 boxPosition = { 0.0f, BOX_START_HEIGHT, 0.0f };

    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();
        MovePlayer(playerPosition, deltaTime);
        UpdateBox(boxPosition, deltaTime);

        BeginDrawing();
        ClearBackground(BLACK);
        BeginMode3D(camera);
        DrawPlane({ 0.0f, 0.0f, 0.0f }, { FLOOR_SIZE, FLOOR_SIZE }, DARKGRAY);
        DrawCube(playerPosition, PLAYER_SIZE, PLAYER_SIZE, PLAYER_SIZE, PURPLE);
        DrawCube(boxPosition, BOX_SIZE, BOX_SIZE, BOX_SIZE, GOLD);
        EndMode3D();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}