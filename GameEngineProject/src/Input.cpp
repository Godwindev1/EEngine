#include "input.h"
#include <stdlib.h>
#include <math.h>

struct Input {
    Vector2 movement;
    Vector2 look;
    Vector2 menuNav;
    bool jumpPressed;
    bool crouchPressed;
    bool crouchDown;
    bool placePressed;
    bool pausePressed;
    bool invLeftPressed;
    bool invRightPressed;
    bool menuConfirmPressed;
    bool menuBackPressed;
};

static float ApplyDeadzone(float value, float deadzone) {
    return (fabsf(value) < deadzone) ? 0.0f : value;
}

Input* Input_Create(void) {
    Input* input = (Input*)malloc(sizeof(Input));
    if (!input) return NULL;
    
    input->movement = Vector2();
    input->look = Vector2();
    input->menuNav = Vector2();
    input->jumpPressed = false;
    input->crouchPressed = false;
    input->crouchDown = false;
    input->placePressed = false;
    input->pausePressed = false;
    input->invLeftPressed = false;
    input->invRightPressed = false;
    input->menuConfirmPressed = false;
    input->menuBackPressed = false;
    
    return input;
}

void Input_Destroy(Input* input) {
    if (input) {
        free(input);
    }
}

void Input_Update(Input* input, const Settings* settings) {
    if (!input || !settings) return;
    
    // Movement (left stick)
    float moveX = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X);
    float moveY = GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_Y);
    
    if (settings->invertLeftX) moveX = -moveX;
    if (settings->invertLeftY) moveY = -moveY;
    
    moveX = ApplyDeadzone(moveX, DEADZONE);
    moveY = ApplyDeadzone(moveY, DEADZONE);
    
    input->movement = Vector2{ moveX, moveY };
    
    // Look (right stick)
    float lookX = GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_X);
    float lookY = GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_Y);
    
    if (settings->invertRightX) lookX = -lookX;
    if (settings->invertRightY) lookY = -lookY;
    
    lookX = ApplyDeadzone(lookX, DEADZONE);
    lookY = ApplyDeadzone(lookY, DEADZONE);
    
    input->look = Vector2{ lookX, lookY };
    
    // Menu navigation (right stick)
    input->menuNav = Vector2{ lookX, lookY };
    
    // Button presses
    input->jumpPressed = IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN);
    input->crouchPressed = IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_THUMB);
    input->crouchDown = IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_THUMB);
    input->placePressed = IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_TRIGGER_1);
    input->pausePressed = IsGamepadButtonPressed(0, GAMEPAD_BUTTON_MIDDLE_RIGHT);
    input->invLeftPressed = IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_LEFT);
    input->invRightPressed = IsGamepadButtonPressed(0, GAMEPAD_BUTTON_LEFT_FACE_RIGHT);
    input->menuConfirmPressed = IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN);
    input->menuBackPressed = IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_LEFT);
}

Vector2 Input_GetMovement(const Input* input) {
    return input ? input->movement : Vector2();
}

Vector2 Input_GetLook(const Input* input) {
    return input ? input->look : Vector2();
}

bool Input_IsJumpPressed(const Input* input) {
    return input ? input->jumpPressed : false;
}

bool Input_IsCrouchPressed(const Input* input) {
    return input ? input->crouchPressed : false;
}

bool Input_IsCrouchDown(const Input* input) {
    return input ? input->crouchDown : false;
}

bool Input_IsPlacePressed(const Input* input) {
    return input ? input->placePressed : false;
}

bool Input_IsPausePressed(const Input* input) {
    return input ? input->pausePressed : false;
}

bool Input_IsInventoryLeftPressed(const Input* input) {
    return input ? input->invLeftPressed : false;
}

bool Input_IsInventoryRightPressed(const Input* input) {
    return input ? input->invRightPressed : false;
}

Vector2 Input_GetMenuNavigation(const Input* input) {
    return input ? input->menuNav : Vector2();
}

bool Input_IsMenuConfirmPressed(const Input* input) {
    return input ? input->menuConfirmPressed : false;
}

bool Input_IsMenuBackPressed(const Input* input) {
    return input ? input->menuBackPressed : false;
}