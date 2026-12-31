#pragma once

#include "config.h"

// RAM copy of the current map. Coins and the exit change during play.
extern char board[MAP_ROWS][MAP_COLS];
extern uint8_t coinsLeft;
extern uint8_t playerCol;
extern uint8_t playerRow;

// Copy a map from flash into board[] and find the player's start.
void loadBoard(const MapInfo* map);

// Move the player by one tile if the target is not a wall. Handles coins and the exit.
void tryMove(int8_t dCol, int8_t dRow);
