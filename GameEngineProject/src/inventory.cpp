#include "inventory.h"
#include <stdlib.h>
#include <string.h>
#include "raylib.h"

struct Inventory {
    InventorySlot slots[INVENTORY_SIZE];
    int selectedSlot;
};

Inventory* Inventory_Create(void) {
    Inventory* inventory = (Inventory*)malloc(sizeof(Inventory));
    if (!inventory) return NULL;

    inventory->selectedSlot = 0;
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        inventory->slots[i].type = BLOCK_NONE;
        inventory->slots[i].count = 0;
    }

    return inventory;
}

void Inventory_Destroy(Inventory* inventory) {
    if (inventory) {
        free(inventory);
    }
}

void Inventory_Init(Inventory* inventory) {
    if (!inventory) return;

    for (int i = 0; i < INVENTORY_SIZE; i++) {
        inventory->slots[i].type = BLOCK_NONE;
        inventory->slots[i].count = 0;
    }

    // Start with some blocks
    inventory->slots[0].type = BLOCK_A;
    inventory->slots[0].count = 64;
    inventory->slots[1].type = BLOCK_B;
    inventory->slots[1].count = 64;

    inventory->selectedSlot = 0;
}

int Inventory_GetSelectedSlot(const Inventory* inventory) {
    return inventory ? inventory->selectedSlot : 0;
}

void Inventory_SetSelectedSlot(Inventory* inventory, int slot) {
    if (!inventory) return;
    if (slot >= 0 && slot < INVENTORY_SIZE) {
        inventory->selectedSlot = slot;
    }
}

void Inventory_SelectNext(Inventory* inventory) {
    if (!inventory) return;
    inventory->selectedSlot = (inventory->selectedSlot + 1) % INVENTORY_SIZE;
}

void Inventory_SelectPrevious(Inventory* inventory) {
    if (!inventory) return;
    inventory->selectedSlot = (inventory->selectedSlot - 1 + INVENTORY_SIZE) % INVENTORY_SIZE;
}

BlockType Inventory_GetSlotType(const Inventory* inventory, int slot) {
    if (!inventory || slot < 0 || slot >= INVENTORY_SIZE) {
        return BLOCK_NONE;
    }
    return inventory->slots[slot].type;
}

int Inventory_GetSlotCount(const Inventory* inventory, int slot) {
    if (!inventory || slot < 0 || slot >= INVENTORY_SIZE) {
        return 0;
    }
    return inventory->slots[slot].count;
}

bool Inventory_DecrementSlot(Inventory* inventory, int slot) {
    if (!inventory || slot < 0 || slot >= INVENTORY_SIZE) {
        return false;
    }

    if (inventory->slots[slot].count > 0) {
        inventory->slots[slot].count--;
        return true;
    }

    return false;
}

bool Inventory_AddItem(Inventory* inventory, BlockType type, int count) {
    if (!inventory || type == BLOCK_NONE || count <= 0) {
        return false;
    }

    // Try to find existing slot with same type
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        if (inventory->slots[i].type == type) {
            inventory->slots[i].count += count;
            return true;
        }
    }

    // Find empty slot
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        if (inventory->slots[i].type == BLOCK_NONE) {
            inventory->slots[i].type = type;
            inventory->slots[i].count = count;
            return true;
        }
    }

    return false;
}

void Inventory_Draw(const Inventory* inventory, int screenWidth, int screenHeight) {
    if (!inventory) return;

    const int slotSize = 60;
    const int spacing = 5;
    const int totalWidth = INVENTORY_SIZE * (slotSize + spacing);
    const int startX = (screenWidth - totalWidth) / 2;
    const int y = screenHeight - 80;

    for (int i = 0; i < INVENTORY_SIZE; i++) {
        Rectangle rect = {
            (float)(startX + i * (slotSize + spacing)),
            (float)y,
            (float)slotSize,
            (float)slotSize
        };

        Color bgColor = (i == inventory->selectedSlot) ? DARKGRAY : GRAY;
        DrawRectangleRec(rect, bgColor);

        if (inventory->slots[i].type != BLOCK_NONE) {
            Color blockColor = (inventory->slots[i].type == BLOCK_A) ? RED : GREEN;
            DrawRectangle(
                (int)(rect.x + 10),
                (int)(rect.y + 10),
                slotSize - 20,
                slotSize - 20,
                blockColor
            );

            DrawText(
                TextFormat("%d", inventory->slots[i].count),
                (int)(rect.x + 5),
                (int)(rect.y + 40),
                20,
                WHITE
            );
        }
    }
}