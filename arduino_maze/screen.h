#pragma once

#include "config.h"

// Start the OLED. Call once in setup().
void initScreen();

void drawMapSelect();
void drawGame();
void drawWin();

// Board stays visible behind the dialog. noSelected chooses which option is highlighted.
void drawQuitDialog(bool noSelected);
