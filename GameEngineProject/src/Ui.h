#ifndef UI_H
#define UI_H

#include "types.h"
#include "raylib.h"

// UI module - handles all menu and HUD rendering
typedef struct UI UI;

// Lifecycle
UI* UI_Create(void);
void UI_Destroy(UI* ui);

// State management
void UI_SetMenuSelection(UI* ui, int selection);
int UI_GetMenuSelection(const UI* ui);
void UI_SetSettingsSelection(UI* ui, int selection);
int UI_GetSettingsSelection(const UI* ui);
void UI_SetStickMoved(UI* ui, bool moved);
bool UI_GetStickMoved(const UI* ui);

// Drawing functions
void UI_DrawPauseMenu(const UI* ui, int screenWidth, int screenHeight);
void UI_DrawSettingsMenu(const UI* ui, const Settings* settings, int screenWidth, int screenHeight);
void UI_DrawGameplayHUD(const UI* ui, int screenWidth, int screenHeight);

#endif // UI_H