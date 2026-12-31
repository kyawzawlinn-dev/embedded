#include "maps.h"

// ----- Map data (stored in flash) -----

const MapInfo MAP_EASY PROGMEM = {
  "EASY",
  {
    {'1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1'},  // row 0 (border)
    {'1','P','0','0','0','1','0','0','C','0','0','0','1','0','0','1'},  // row 1
    {'1','0','1','1','0','1','0','1','1','1','0','1','1','0','1','1'},  // row 2
    {'1','0','0','1','0','0','0','0','0','0','0','0','0','0','E','1'},  // row 3
    {'1','1','0','1','1','1','1','1','1','1','1','1','1','0','1','1'},  // row 4
    {'1','C','0','0','0','0','0','0','0','0','0','0','0','0','0','1'},  // row 5
    {'1','1','1','1','1','1','1','1','1','1','1','1','1','1','1','1'},  // row 6 (border)
  }
};

const MapInfo MAP_OPEN PROGMEM = { "OPEN", {
  "1111111111111111",
  "1P00000000000001",
  "1011110111101101",
  "1000000000C00001",
  "1011101111101101",
  "100000000000CE01",
  "1111111111111111",
}};

const MapInfo MAP_CROSS PROGMEM = { "CROSS", {
  "1111111111111111",
  "1P000000C0000001",
  "1011111111111101",
  "1C00000000000001",
  "1011111011111101",
  "10000000000000E1",
  "1111111111111111",
}};

const MapInfo MAP_MAZE PROGMEM = { "MAZE", {
  "1111111111111111",
  "1P00100010000001",
  "1011101011111101",
  "100010C010000101",
  "1110111011101101",
  "1C0000000000E001",
  "1111111111111111",
}};

const MapInfo MAP_BAD PROGMEM = { "BAD", {
  "1111111111111111",
  "1P00000000000001",
  "1011110111101101",
  "1000000000C00001",
  "1011101111101101",
  "100000000P0C0001",
  "1111111111111111",
}};

const MapInfo MAP_WALL PROGMEM = { "WALL", {
  "1111111111111111",
  "1P000000100C0001",
  "1000000010000001",
  "1000000010E00001",
  "1000000010000001",
  "1000000010000001",
  "1111111111111111",
}};

const MapInfo* const MAPS[MAP_COUNT] = { &MAP_EASY, &MAP_OPEN, &MAP_CROSS, &MAP_MAZE, &MAP_BAD, &MAP_WALL };

// ----- Helpers -----

char tileAt(const MapInfo* map, uint8_t col, uint8_t row) {
  return pgm_read_byte(&map->tiles[row][col]);
}

uint8_t countTile(const MapInfo* map, char wanted) {
  uint8_t n = 0;
  for (uint8_t row = 0; row < MAP_ROWS; row++) {
    for (uint8_t col = 0; col < MAP_COLS; col++) {
      if (tileAt(map, col, row) == wanted) {
        n++;
      }
    }
  }
  return n;
}

uint8_t countCoins(const MapInfo* map) {
  return countTile(map, TILE_COIN);
}

// Flood fill from the player over non-wall tiles. Returns true if every coin and the exit are reached.
static bool canReachAll(const MapInfo* map) {
  uint16_t seen[MAP_ROWS] = {0};  // bit c of seen[r] = tile (c, r) visited
  uint8_t stack[MAP_CELLS];
  uint8_t top = 0;

  uint8_t startCol = 0;
  uint8_t startRow = 0;
  for (uint8_t row = 0; row < MAP_ROWS; row++) {
    for (uint8_t col = 0; col < MAP_COLS; col++) {
      if (tileAt(map, col, row) == TILE_PLAYER) {
        startCol = col;
        startRow = row;
      }
    }
  }

  stack[top++] = startRow * MAP_COLS + startCol;
  seen[startRow] |= (uint16_t)1 << startCol;

  const int8_t dCol[4] = { 1, -1, 0, 0 };
  const int8_t dRow[4] = { 0, 0, 1, -1 };

  while (top > 0) {
    const uint8_t cell = stack[--top];
    const int8_t col = cell % MAP_COLS;
    const int8_t row = cell / MAP_COLS;

    for (uint8_t d = 0; d < 4; d++) {
      const int8_t nCol = col + dCol[d];
      const int8_t nRow = row + dRow[d];

      if (nCol < 0 || nCol >= MAP_COLS || nRow < 0 || nRow >= MAP_ROWS) continue;
      if (tileAt(map, nCol, nRow) == TILE_WALL) continue;
      if (seen[nRow] & ((uint16_t)1 << nCol)) continue;

      seen[nRow] |= (uint16_t)1 << nCol;
      stack[top++] = nRow * MAP_COLS + nCol;
    }
  }

  for (uint8_t row = 0; row < MAP_ROWS; row++) {
    for (uint8_t col = 0; col < MAP_COLS; col++) {
      const char t = tileAt(map, col, row);
      if ((t == TILE_COIN || t == TILE_EXIT) && !(seen[row] & ((uint16_t)1 << col))) {
        return false;
      }
    }
  }
  return true;
}

// ----- Public API -----

MapError validateMap(const MapInfo* map) {
  if (countTile(map, TILE_PLAYER) != 1 || countTile(map, TILE_EXIT) != 1) {
    return MAP_ERR_COUNT;
  }

  for (uint8_t col = 0; col < MAP_COLS; col++) {
    if (tileAt(map, col, 0) != TILE_WALL || tileAt(map, col, MAP_ROWS - 1) != TILE_WALL) {
      return MAP_ERR_BORDER;
    }
  }
  for (uint8_t row = 0; row < MAP_ROWS; row++) {
    if (tileAt(map, 0, row) != TILE_WALL || tileAt(map, MAP_COLS - 1, row) != TILE_WALL) {
      return MAP_ERR_BORDER;
    }
  }

  if (countTile(map, TILE_COIN) == 0) {
    return MAP_ERR_NO_COIN;
  }

  if (!canReachAll(map)) {
    return MAP_ERR_UNREACHABLE;
  }
  return MAP_OK;
}

const char* errorText(MapError e) {
  switch (e) {
    case MAP_ERR_BORDER:      return "Border has a gap";
    case MAP_ERR_NO_COIN:     return "No coins";
    case MAP_ERR_UNREACHABLE: return "Coin/exit blocked";
    default:                  return "";
  }
}
