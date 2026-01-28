#ifndef WORLD_H
#define WORLD_H

#include "types.h"
#include "raylib.h"

// World module - manages voxel world state and rendering
typedef struct World World;

// Lifecycle
World* World_Create(void);
void World_Destroy(World* world);

// World generation
void World_Generate(World* world);

// Block operations
BlockType World_GetBlock(const World* world, int x, int y, int z);
void World_SetBlock(World* world, int x, int y, int z, BlockType type);
bool World_IsValidPosition(int x, int y, int z);

// Collision and physics queries
bool World_CheckCollision(const World* world, Vector3 pos, float playerHeight);
float World_GetGroundHeight(const World* world, Vector3 pos);

// Rendering
void World_Draw(const World* world);

#endif // WORLD_H