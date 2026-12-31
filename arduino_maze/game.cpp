#include "game.h"
#include "maps.h"

char board[MAP_ROWS][MAP_COLS];
uint8_t coinsLeft = 0;
uint8_t playerCol = 0;
uint8_t playerRow = 0;

void loadBoard(const MapInfo* map) {
  coinsLeft = 0;
  for (uint8_t row = 0; row < MAP_ROWS; row++) {
    for (uint8_t col = 0; col < MAP_COLS; col++) {
      char t = tileAt(map, col, row);
      if (t == TILE_PLAYER) {
        playerCol = col;
        playerRow = row;
        t = TILE_FLOOR;
      }
      if (t == TILE_COIN) {
        coinsLeft++;
      }
      board[row][col] = t;
    }
  }
}

void tryMove(int8_t dCol, int8_t dRow) {
  const int8_t newCol = (int8_t)playerCol + dCol;
  const int8_t newRow = (int8_t)playerRow + dRow;

  if (newCol < 0 || newCol >= MAP_COLS || newRow < 0 || newRow >= MAP_ROWS) {
    return;
  }

  const char target = board[newRow][newCol];
  if (target == TILE_WALL) {
    return;
  }

  playerCol = (uint8_t)newCol;
  playerRow = (uint8_t)newRow;
  needRedraw = true;

  if (target == TILE_COIN) {
    board[playerRow][playerCol] = TILE_FLOOR;
    coinsLeft--;
  }
  if (target == TILE_EXIT && coinsLeft == 0) {
    screen = SCREEN_WIN;
  }
}
