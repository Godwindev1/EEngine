#include "world.h"
#include <stdlib.h>
#include <time.h>
#include "raymath.h"

struct World {
    BlockType blocks[WORLD_SIZE_X][WORLD_SIZE_Y][WORLD_SIZE_Z];
};

World* World_Create(void) {
    World* world = (World*)malloc(sizeof(World));
    if (!world) return NULL;

    // Initialize all blocks to BLOCK_NONE
    for (int x = 0; x < WORLD_SIZE_X; x++) {
        for (int y = 0; y < WORLD_SIZE_Y; y++) {
            for (int z = 0; z < WORLD_SIZE_Z; z++) {
                world->blocks[x][y][z] = BLOCK_NONE;
            }
        }
    }

    return world;
}

void World_Destroy(World* world) {
    if (world) {
        free(world);
    }
}

void World_Generate(World* world) {
    if (!world) return;

    srand((unsigned int)time(NULL));

    for (int x = 0; x < WORLD_SIZE_X; x++) {
        for (int y = 0; y < WORLD_SIZE_Y; y++) {
            for (int z = 0; z < WORLD_SIZE_Z; z++) {
                if (y == 0) {
                    world->blocks[x][y][z] = (rand() % 2 == 0) ? BLOCK_A : BLOCK_B;
                }
                else {
                    world->blocks[x][y][z] = BLOCK_NONE;
                }
            }
        }
    }
}

BlockType World_GetBlock(const World* world, int x, int y, int z) {
    if (!world || !World_IsValidPosition(x, y, z)) {
        return BLOCK_NONE;
    }
    return world->blocks[x][y][z];
}

void World_SetBlock(World* world, int x, int y, int z, BlockType type) {
    if (!world || !World_IsValidPosition(x, y, z)) {
        return;
    }
    world->blocks[x][y][z] = type;
}

bool World_IsValidPosition(int x, int y, int z) {
    return x >= 0 && x < WORLD_SIZE_X &&
        y >= 0 && y < WORLD_SIZE_Y &&
        z >= 0 && z < WORLD_SIZE_Z;
}

bool World_CheckCollision(const World* world, Vector3 pos, float playerHeight) {
    if (!world) return false;

    for (int x = 0; x < WORLD_SIZE_X; x++) {
        for (int y = 0; y < WORLD_SIZE_Y; y++) {
            for (int z = 0; z < WORLD_SIZE_Z; z++) {
                if (world->blocks[x][y][z] != BLOCK_NONE) {
                    Vector3 blockPos = {
                        x * BLOCK_SIZE,
                        y * BLOCK_SIZE,
                        z * BLOCK_SIZE
                    };
                    float half = BLOCK_SIZE / 2.0f;

                    if (pos.x > blockPos.x - half && pos.x < blockPos.x + half &&
                        pos.y > blockPos.y - 0.1f && pos.y < blockPos.y + BLOCK_SIZE &&
                        pos.z > blockPos.z - half && pos.z < blockPos.z + half) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

float World_GetGroundHeight(const World* world, Vector3 pos) {
    if (!world) return 0.0f;

    for (int y = WORLD_SIZE_Y - 1; y >= 0; y--) {
        for (int x = 0; x < WORLD_SIZE_X; x++) {
            for (int z = 0; z < WORLD_SIZE_Z; z++) {
                if (world->blocks[x][y][z] != BLOCK_NONE) {
                    Vector3 blockPos = {
                        x * BLOCK_SIZE,
                        y * BLOCK_SIZE,
                        z * BLOCK_SIZE
                    };
                    float half = BLOCK_SIZE / 2.0f;

                    if (pos.x > blockPos.x - half && pos.x < blockPos.x + half &&
                        pos.z > blockPos.z - half && pos.z < blockPos.z + half) {
                        return blockPos.y + BLOCK_SIZE;
                    }
                }
            }
        }
    }
    return 0.0f;
}

void World_Draw(const World* world) {
    if (!world) return;

    for (int x = 0; x < WORLD_SIZE_X; x++) {
        for (int y = 0; y < WORLD_SIZE_Y; y++) {
            for (int z = 0; z < WORLD_SIZE_Z; z++) {
                if (world->blocks[x][y][z] == BLOCK_NONE) continue;

                Color color = (world->blocks[x][y][z] == BLOCK_A) ? RED : GREEN;
                Vector3 pos = { x * BLOCK_SIZE, y * BLOCK_SIZE, z * BLOCK_SIZE };

                DrawCube(pos, BLOCK_SIZE, BLOCK_SIZE, BLOCK_SIZE, color);
                DrawCubeWires(pos, BLOCK_SIZE, BLOCK_SIZE, BLOCK_SIZE, BLACK);
            }
        }
    }
}