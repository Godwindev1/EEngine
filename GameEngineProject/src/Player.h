#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"
#include "types.h"
#include <stdbool.h>

// Player module - manages player state and physics
typedef struct Player Player;

// Lifecycle
Player* Player_Create(Vector3 startPos);
void Player_Destroy(Player* player);

// State queries
Vector3 Player_GetPosition(const Player* player);
Vector3 Player_GetForward(const Player* player);
Camera3D Player_GetCamera(const Player* player);
bool Player_IsGrounded(const Player* player);
bool Player_IsCrouching(const Player* player);

// Physics update
void Player_Update(Player* player, float deltaTime, float groundHeight);
void Player_ApplyMovement(Player* player, Vector3 moveDir, float speed, float deltaTime);
void Player_Jump(Player* player);
void Player_SetCrouching(Player* player, bool crouching);

// Camera control
void Player_UpdateLook(Player* player, float lookX, float lookY, float sensX, float sensY);

#endif // PLAYER_H