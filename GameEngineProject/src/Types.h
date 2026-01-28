#ifndef TYPES_H
#define TYPES_H

#include "raylib.h"

// Game constants
#define WORLD_SIZE_X 16
#define WORLD_SIZE_Y 4
#define WORLD_SIZE_Z 16
#define BLOCK_SIZE 1.0f
#define INVENTORY_SIZE 8

#define PLAYER_SPEED 8.0f
#define JUMP_FORCE 8.0f
#define GRAVITY 20.0f
#define DEADZONE 0.2f

// Enums
typedef enum {
    STATE_GAMEPLAY,
    STATE_PAUSE,
    STATE_SETTINGS
} GameState;

typedef enum {
    BLOCK_NONE = 0,
    BLOCK_A,
    BLOCK_B
} BlockType;

// Structs
typedef struct {
    float lookSensitivityX;
    float lookSensitivityY;
    bool crouchToggle;
    bool invertLeftX;
    bool invertLeftY;
    bool invertRightX;
    bool invertRightY;
} Settings;

typedef struct {
    BlockType type;
    int count;
} InventorySlot;

#endif // TYPES_H