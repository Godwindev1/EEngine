#ifndef GAME_STATE_H
#define GAME_STATE_H

#include "types.h"
#include "world.h"
#include "inventory.h"
#include "player.h"
#include "input.h"
#include "ui.h"

// Game state module - orchestrates all game systems
typedef struct Game Game;

// Lifecycle
Game* Game_Create(int screenWidth, int screenHeight);
void Game_Destroy(Game* game);

// Main loop
void Game_Update(Game* game);
void Game_Render(Game* game);

// State queries
bool Game_ShouldQuit(const Game* game);

#endif // GAME_STATE_H