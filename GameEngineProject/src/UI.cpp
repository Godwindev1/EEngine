#include "ui.h"
#include <stdlib.h>

struct UI {
    int menuSelection;
    int settingsSelection;
    bool stickMoved;
};

UI* UI_Create(void) {
    UI* ui = (UI*)malloc(sizeof(UI));
    if (!ui) return NULL;

    ui->menuSelection = 0;
    ui->settingsSelection = 0;
    ui->stickMoved = false;

    return ui;
}

void UI_Destroy(UI* ui) {
    if (ui) {
        free(ui);
    }
}

void UI_SetMenuSelection(UI* ui, int selection) {
    if (ui) {
        ui->menuSelection = selection;
    }
}

int UI_GetMenuSelection(const UI* ui) {
    return ui ? ui->menuSelection : 0;
}

void UI_SetSettingsSelection(UI* ui, int selection) {
    if (ui) {
        ui->settingsSelection = selection;
    }
}

int UI_GetSettingsSelection(const UI* ui) {
    return ui ? ui->settingsSelection : 0;
}

void UI_SetStickMoved(UI* ui, bool moved) {
    if (ui) {
        ui->stickMoved = moved;
    }
}

bool UI_GetStickMoved(const UI* ui) {
    return ui ? ui->stickMoved : false;
}

void UI_DrawPauseMenu(const UI* ui, int screenWidth, int screenHeight) {
    if (!ui) return;

    DrawText("PAUSED", screenWidth / 2 - 50, 60, 30, RAYWHITE);

    const char* settingsText = (ui->menuSelection == 0) ? "> Settings" : "  Settings";
    const char* resumeText = (ui->menuSelection == 1) ? "> Resume" : "  Resume";

    DrawText(settingsText, screenWidth / 2 - 60, 160, 25, RAYWHITE);
    DrawText(resumeText, screenWidth / 2 - 60, 200, 25, RAYWHITE);
}

void UI_DrawSettingsMenu(const UI* ui, const Settings* settings, int screenWidth, int screenHeight) {
    if (!ui || !settings) return;

    DrawText("SETTINGS", screenWidth / 2 - 70, 60, 30, RAYWHITE);

    int y = 160;
    const int lineHeight = 40;

    // Reset to Defaults
    const char* prefix = (ui->settingsSelection == 0) ? ">" : " ";
    DrawText(TextFormat("%s Reset to Defaults", prefix), screenWidth / 2 - 120, y, 25, RAYWHITE);
    y += lineHeight;

    // X Sensitivity
    prefix = (ui->settingsSelection == 1) ? ">" : " ";
    DrawText(TextFormat("%s X Sensitivity: %.0f", prefix, settings->lookSensitivityX),
        screenWidth / 2 - 120, y, 25, RAYWHITE);
    y += lineHeight;

    // Y Sensitivity
    prefix = (ui->settingsSelection == 2) ? ">" : " ";
    DrawText(TextFormat("%s Y Sensitivity: %.0f", prefix, settings->lookSensitivityY),
        screenWidth / 2 - 120, y, 25, RAYWHITE);
    y += lineHeight;

    // Crouch Toggle
    prefix = (ui->settingsSelection == 3) ? ">" : " ";
    const char* crouchMode = settings->crouchToggle ? "Toggle" : "Hold";
    DrawText(TextFormat("%s Crouch: %s", prefix, crouchMode),
        screenWidth / 2 - 120, y, 25, RAYWHITE);
    y += lineHeight;

    // Invert Left X
    prefix = (ui->settingsSelection == 4) ? ">" : " ";
    const char* invLeftX = settings->invertLeftX ? "On" : "Off";
    DrawText(TextFormat("%s Invert Left X: %s", prefix, invLeftX),
        screenWidth / 2 - 120, y, 25, RAYWHITE);
    y += lineHeight;

    // Invert Left Y
    prefix = (ui->settingsSelection == 5) ? ">" : " ";
    const char* invLeftY = settings->invertLeftY ? "On" : "Off";
    DrawText(TextFormat("%s Invert Left Y: %s", prefix, invLeftY),
        screenWidth / 2 - 120, y, 25, RAYWHITE);
    y += lineHeight;

    // Invert Right X
    prefix = (ui->settingsSelection == 6) ? ">" : " ";
    const char* invRightX = settings->invertRightX ? "On" : "Off";
    DrawText(TextFormat("%s Invert Right X: %s", prefix, invRightX),
        screenWidth / 2 - 120, y, 25, RAYWHITE);
    y += lineHeight;

    // Invert Right Y
    prefix = (ui->settingsSelection == 7) ? ">" : " ";
    const char* invRightY = settings->invertRightY ? "On" : "Off";
    DrawText(TextFormat("%s Invert Right Y: %s", prefix, invRightY),
        screenWidth / 2 - 120, y, 25, RAYWHITE);
    y += lineHeight;

    DrawText("Press B to go back", screenWidth / 2 - 80, 500, 20, GRAY);
}

void UI_DrawGameplayHUD(const UI* ui, int screenWidth, int screenHeight) {
    (void)ui; // Unused parameter
    DrawText("Press Start for menu", 10, 10, 20, WHITE);
}