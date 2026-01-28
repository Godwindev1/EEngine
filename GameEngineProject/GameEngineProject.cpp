#include "raylib.h"
#include <cmath>
#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "Xinput.lib")


// --------------------------------------------------
// Globals
// --------------------------------------------------
Vector2 position = { 300.0f, 200.0f };
bool squareRed = false;

const float speed = 300.0f;
const float DEADZONE = 0.25f;
const float SIZE = 50.0f;

// --------------------------------------------------
// Utility
// --------------------------------------------------
float NormalizeAxis(float value)
{
    return (fabsf(value) < DEADZONE) ? 0.0f : value;
}

float ClampFloat(float v, float min, float max)
{
    return (v < min) ? min : (v > max) ? max : v;
}


// --------------------------------------------------
// main
// --------------------------------------------------
int main()
{
    InitWindow(800, 600, "Raylib XInput Example");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();

        // --------------------------------------
        // Gamepad Input
        // --------------------------------------
        if (IsGamepadAvailable(0))
        {
            float lx = NormalizeAxis(GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X));
            float ly = NormalizeAxis(GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_Y));

            position.x += lx * speed * dt;
            position.y += ly * speed * dt;

            if (IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))
            {
                squareRed = !squareRed;
            }
        }

        // Clamp to window bounds
        position.x = ClampFloat(position.x, 0.0f, GetScreenWidth() - SIZE);
        position.y = ClampFloat(position.y, 0.0f, GetScreenHeight() - SIZE);

        // --------------------------------------
        // Rendering
        // --------------------------------------
        BeginDrawing();
        ClearBackground(Color{ 20, 20, 20, 255 });

        DrawRectangle(
            (int)position.x,
            (int)position.y,
            (int)SIZE,
            (int)SIZE,
            squareRed ? RED : GREEN
        );

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
