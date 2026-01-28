#include "player.h"
#include "raymath.h"
#include <stdlib.h>
#include <math.h>

struct Player {
    Camera3D camera;
    Vector3 velocity;
    float pitch;
    float yaw;
    bool isGrounded;
    bool crouching;
};

Player* Player_Create(Vector3 startPos) {
    Player* player = (Player*)malloc(sizeof(Player));
    if (!player) return NULL;

    player->camera.position = startPos;
    player->camera.target = (Vector3){ startPos.x, startPos.y, startPos.z - 1.0f };
    player->camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    player->camera.fovy = 60.0f;
    player->camera.projection = CAMERA_PERSPECTIVE;

    player->velocity = Vector3Zero();
    player->pitch = 0.0f;
    player->yaw = 0.0f;
    player->isGrounded = false;
    player->crouching = false;

    return player;
}

void Player_Destroy(Player* player) {
    if (player) {
        free(player);
    }
}

Vector3 Player_GetPosition(const Player* player) {
    return player ? player->camera.position : Vector3Zero();
}

Vector3 Player_GetForward(const Player* player) {
    if (!player) return (Vector3) { 0, 0, -1 };
    return (Vector3) {
        sinf(DEG2RAD * player->yaw),
            0,
            cosf(DEG2RAD * player->yaw)
    };
}

Camera3D Player_GetCamera(const Player* player) {
    return player ? player->camera : (Camera3D) { 0 };
}

bool Player_IsGrounded(const Player* player) {
    return player ? player->isGrounded : false;
}

bool Player_IsCrouching(const Player* player) {
    return player ? player->crouching : false;
}

void Player_Update(Player* player, float deltaTime, float groundHeight) {
    if (!player) return;

    // Apply gravity
    player->velocity.y -= GRAVITY * deltaTime;

    // Update vertical position
    player->camera.position.y += player->velocity.y * deltaTime;

    // Ground collision
    const float playerHeight = 1.0f;
    if (player->camera.position.y <= groundHeight + playerHeight) {
        player->camera.position.y = groundHeight + playerHeight;
        player->velocity.y = 0;
        player->isGrounded = true;
    }
    else {
        player->isGrounded = false;
    }
}

void Player_ApplyMovement(Player* player, Vector3 moveDir, float speed, float deltaTime) {
    if (!player) return;

    Vector3 movement = Vector3Scale(moveDir, speed * deltaTime);
    player->camera.position = Vector3Add(player->camera.position, movement);
}

void Player_Jump(Player* player) {
    if (!player || !player->isGrounded) return;

    player->velocity.y = JUMP_FORCE;
    player->isGrounded = false;
}

void Player_SetCrouching(Player* player, bool crouching) {
    if (player) {
        player->crouching = crouching;
    }
}

void Player_UpdateLook(Player* player, float lookX, float lookY, float sensX, float sensY) {
    if (!player) return;

    player->yaw -= lookX * sensX * 0.5f;
    player->pitch -= lookY * sensY * 0.5f;

    // Clamp pitch
    if (player->pitch > 89.0f) player->pitch = 89.0f;
    if (player->pitch < -89.0f) player->pitch = -89.0f;

    // Update camera target
    Vector3 forward = Player_GetForward(player);
    player->camera.target.x = player->camera.position.x + forward.x;
    player->camera.target.y = player->camera.position.y + sinf(DEG2RAD * player->pitch);
    player->camera.target.z = player->camera.position.z + forward.z;
}