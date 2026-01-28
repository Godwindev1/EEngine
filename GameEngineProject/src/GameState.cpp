#include "GameState.h"
#include "raymath.h"
#include <stdlib.h>
#include <math.h>

struct Game {
    // Screen dimensions
    int screenWidth;
    int screenHeight;

    // Game systems
    World* world;
    Inventory* inventory;
    Player* player;
    Input* input;
    UI* ui;

    // Game state
    GameState state;
    Settings settings;
    bool toggleCrouchState;
};

// Forward declarations
static void Game_UpdateGameplay(Game* game);
static void Game_UpdatePauseMenu(Game* game);
static void Game_UpdateSettingsMenu(Game* game);
static void Game_PlaceBlock(Game* game);

Game* Game_Create(int screenWidth, int screenHeight) {
    Game* game = (Game*)malloc(sizeof(Game));
    if (!game) return NULL;

    game->screenWidth = screenWidth;
    game->screenHeight = screenHeight;

    // Create subsystems
    game->world = World_Create();
    game->inventory = Inventory_Create();
    game->player = Player_Create(Vector3 { 0.0f, 2.0f, 4.0f });
    game->input = Input_Create();
    game->ui = UI_Create();

    if (!game->world || !game->inventory || !game->player || !game->input || !game->ui) {
        Game_Destroy(game);
        return NULL;
    }

    // Initialize systems
    World_Generate(game->world);
    Inventory_Init(game->inventory);

    // Initialize settings
    game->settings.lookSensitivityX = 5.0f;
    game->settings.lookSensitivityY = 5.0f;
    game->settings.crouchToggle = false;
    game->settings.invertLeftX = false;
    game->settings.invertLeftY = false;
    game->settings.invertRightX = false;
    game->settings.invertRightY = false;

    game->state = STATE_GAMEPLAY;
    game->toggleCrouchState = false;

    return game;
}

void Game_Destroy(Game* game) {
    if (!game) return;

    World_Destroy(game->world);
    Inventory_Destroy(game->inventory);
    Player_Destroy(game->player);
    Input_Destroy(game->input);
    UI_Destroy(game->ui);

    free(game);
}

void Game_Update(Game* game) {
    if (!game) return;

    // Update input
    Input_Update(game->input, &game->settings);

    // Handle pause toggle
    if (Input_IsPausePressed(game->input)) {
        if (game->state == STATE_GAMEPLAY) {
            game->state = STATE_PAUSE;
        }
        else if (game->state == STATE_PAUSE) {
            game->state = STATE_GAMEPLAY;
        }
    }

    // Update based on current state
    switch (game->state) {
    case STATE_GAMEPLAY:
        Game_UpdateGameplay(game);
        break;
    case STATE_PAUSE:
        Game_UpdatePauseMenu(game);
        break;
    case STATE_SETTINGS:
        Game_UpdateSettingsMenu(game);
        break;
    }
}

static void Game_UpdateGameplay(Game* game) {
    float deltaTime = GetFrameTime();

    // Get input
    Vector2 movement = Input_GetMovement(game->input);
    Vector2 look = Input_GetLook(game->input);

    // Update camera look
    Player_UpdateLook(game->player,
        look.x, look.y,
        game->settings.lookSensitivityX,
        game->settings.lookSensitivityY);

    // Calculate movement direction
    Vector3 forward = Player_GetForward(game->player);
    Vector3 right = { -cosf(DEG2RAD * 0), 0, sinf(DEG2RAD * 0) }; // Simplified

    // Proper right vector from forward
    right.x = -cosf(atan2f(forward.x, forward.z));
    right.z = sinf(atan2f(forward.x, forward.z));

    Vector3 moveDir = Vector3Zero();
    moveDir = Vector3Add(moveDir, Vector3Scale(right, movement.x));
    moveDir = Vector3Add(moveDir, Vector3Scale(forward, movement.y));

    if (Vector3Length(moveDir) > 0) {
        moveDir = Vector3Normalize(moveDir);
    }

    // Handle crouching
    if (game->settings.crouchToggle) {
        if (Input_IsCrouchPressed(game->input)) {
            game->toggleCrouchState = !game->toggleCrouchState;
        }
        Player_SetCrouching(game->player, game->toggleCrouchState);
    }
    else {
        Player_SetCrouching(game->player, Input_IsCrouchDown(game->input));
    }

    // Apply movement speed
    float currentSpeed = PLAYER_SPEED * (Player_IsCrouching(game->player) ? 0.5f : 1.0f);

    // Check collision before moving
    Vector3 potentialPos = Player_GetPosition(game->player);
    potentialPos = Vector3Add(potentialPos, Vector3Scale(moveDir, currentSpeed * deltaTime));

    if (!World_CheckCollision(game->world, potentialPos, 1.8f)) {
        Player_ApplyMovement(game->player, moveDir, currentSpeed, deltaTime);
    }

    // Handle jumping
    if (Input_IsJumpPressed(game->input) && Player_IsGrounded(game->player)) {
        Player_Jump(game->player);
    }

    // Update physics
    Vector3 playerPos = Player_GetPosition(game->player);
    float groundHeight = World_GetGroundHeight(game->world, playerPos);
    Player_Update(game->player, deltaTime, groundHeight);

    // Inventory selection
    if (Input_IsInventoryLeftPressed(game->input)) {
        Inventory_SelectPrevious(game->inventory);
    }
    if (Input_IsInventoryRightPressed(game->input)) {
        Inventory_SelectNext(game->inventory);
    }

    // Place block
    if (Input_IsPlacePressed(game->input)) {
        Game_PlaceBlock(game);
    }
}

static void Game_UpdatePauseMenu(Game* game) {
    Vector2 navStick = Input_GetMenuNavigation(game->input);
    bool stickMoved = UI_GetStickMoved(game->ui);

    // Vertical navigation (debounced)
    if (fabsf(navStick.y) > 0.5f && !stickMoved) {
        int menuSelection = UI_GetMenuSelection(game->ui);

        if (navStick.y > 0.5f) { // down
            menuSelection--;
        }
        else if (navStick.y < -0.5f) { // up
            menuSelection++;
        }

        if (menuSelection < 0) menuSelection = 1;
        if (menuSelection > 1) menuSelection = 0;

        UI_SetMenuSelection(game->ui, menuSelection);
        UI_SetStickMoved(game->ui, true);
    }

    if (fabsf(navStick.y) < 0.3f) {
        UI_SetStickMoved(game->ui, false);
    }

    // Handle selection
    if (Input_IsMenuConfirmPressed(game->input)) {
        int selection = UI_GetMenuSelection(game->ui);
        if (selection == 0) {
            game->state = STATE_SETTINGS;
        }
        else if (selection == 1) {
            game->state = STATE_GAMEPLAY;
        }
    }
}

static void Game_UpdateSettingsMenu(Game* game) {
    Vector2 navStick = Input_GetMenuNavigation(game->input);
    bool stickMoved = UI_GetStickMoved(game->ui);

    // Vertical navigation (debounced)
    if (fabsf(navStick.y) > 0.5f && !stickMoved) {
        int settingsSelection = UI_GetSettingsSelection(game->ui);

        if (navStick.y > 0.5f) { // down
            settingsSelection--;
        }
        else if (navStick.y < -0.5f) { // up
            settingsSelection++;
        }

        if (settingsSelection < 0) settingsSelection = 8;
        if (settingsSelection > 8) settingsSelection = 0;

        UI_SetSettingsSelection(game->ui, settingsSelection);
        UI_SetStickMoved(game->ui, true);
    }

    if (fabsf(navStick.y) < 0.3f) {
        UI_SetStickMoved(game->ui, false);
    }

    // Handle selection
    if (Input_IsMenuConfirmPressed(game->input)) {
        int selection = UI_GetSettingsSelection(game->ui);

        switch (selection) {
        case 0: // Reset defaults
            game->settings.lookSensitivityX = 5.0f;
            game->settings.lookSensitivityY = 5.0f;
            game->settings.crouchToggle = false;
            game->settings.invertLeftX = false;
            game->settings.invertLeftY = false;
            game->settings.invertRightX = false;
            game->settings.invertRightY = false;
            break;
        case 1:
            game->settings.lookSensitivityX = ((int)game->settings.lookSensitivityX % 10) + 1;
            break;
        case 2:
            game->settings.lookSensitivityY = ((int)game->settings.lookSensitivityY % 10) + 1;
            break;
        case 3:
            game->settings.crouchToggle = !game->settings.crouchToggle;
            break;
        case 4:
            game->settings.invertLeftX = !game->settings.invertLeftX;
            break;
        case 5:
            game->settings.invertLeftY = !game->settings.invertLeftY;
            break;
        case 6:
            game->settings.invertRightX = !game->settings.invertRightX;
            break;
        case 7:
            game->settings.invertRightY = !game->settings.invertRightY;
            break;
        }
    }

    // Back button
    if (Input_IsMenuBackPressed(game->input)) {
        game->state = STATE_PAUSE;
    }
}

static void Game_PlaceBlock(Game* game) {
    int selectedSlot = Inventory_GetSelectedSlot(game->inventory);
    int count = Inventory_GetSlotCount(game->inventory, selectedSlot);

    if (count <= 0) return;

    Vector3 playerPos = Player_GetPosition(game->player);
    Vector3 forward = Player_GetForward(game->player);

    int x = (int)roundf(playerPos.x + forward.x * 2);
    int y = (int)roundf(playerPos.y + forward.y * 2);
    int z = (int)roundf(playerPos.z + forward.z * 2);

    if (World_IsValidPosition(x, y, z)) {
        if (World_GetBlock(game->world, x, y, z) == BLOCK_NONE) {
            BlockType type = Inventory_GetSlotType(game->inventory, selectedSlot);
            World_SetBlock(game->world, x, y, z, type);
            Inventory_DecrementSlot(game->inventory, selectedSlot);
        }
    }
}

void Game_Render(Game* game) {
    if (!game) return;

    BeginDrawing();

    if (game->state == STATE_GAMEPLAY) {
        ClearBackground(SKYBLUE);

        Camera3D camera = Player_GetCamera(game->player);
        BeginMode3D(camera);
        World_Draw(game->world);
        EndMode3D();

        Inventory_Draw(game->inventory, game->screenWidth, game->screenHeight);
        UI_DrawGameplayHUD(game->ui, game->screenWidth, game->screenHeight);

    }
    else if (game->state == STATE_PAUSE) {
        ClearBackground(BLACK);
        UI_DrawPauseMenu(game->ui, game->screenWidth, game->screenHeight);

    }
    else if (game->state == STATE_SETTINGS) {
        ClearBackground(BLACK);
        UI_DrawSettingsMenu(game->ui, &game->settings, game->screenWidth, game->screenHeight);
    }

    EndDrawing();
}

bool Game_ShouldQuit(const Game* game) {
    (void)game; // Unused
    return WindowShouldClose();
}