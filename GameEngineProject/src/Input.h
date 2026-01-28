#ifndef INPUT_H
#define INPUT_H

#include "types.h"
#include "raylib.h"

// Input module - handles gamepad input and applies settings
typedef struct Input Input;

// Lifecycle
Input* Input_Create(void);
void Input_Destroy(Input* input);

// Update
void Input_Update(Input* input, const Settings* settings);

// Movement queries
Vector2 Input_GetMovement(const Input* input);
Vector2 Input_GetLook(const Input* input);

// Button queries
bool Input_IsJumpPressed(const Input* input);
bool Input_IsCrouchPressed(const Input* input);
bool Input_IsCrouchDown(const Input* input);
bool Input_IsPlacePressed(const Input* input);
bool Input_IsPausePressed(const Input* input);
bool Input_IsInventoryLeftPressed(const Input* input);
bool Input_IsInventoryRightPressed(const Input* input);

// Menu navigation
Vector2 Input_GetMenuNavigation(const Input* input);
bool Input_IsMenuConfirmPressed(const Input* input);
bool Input_IsMenuBackPressed(const Input* input);

#endif // INPUT_H