#pragma once

#include <Arduino.h>
#include <avr/pgmspace.h>

// ----- Enums -----
enum Button : uint8_t { BTN_UP, BTN_DOWN, BTN_LEFT, BTN_RIGHT, BTN_RE, BTN_COUNT };
enum Tile : char { TILE_FLOOR = '0', TILE_WALL = '1', TILE_PLAYER = 'P', TILE_COIN = 'C', TILE_EXIT = 'E' };
enum Screen : uint8_t { SCREEN_SELECT, SCREEN_GAME, SCREEN_WIN, SCREEN_QUIT };
enum MapError : uint8_t { MAP_OK, MAP_ERR_COUNT, MAP_ERR_BORDER, MAP_ERR_NO_COIN, MAP_ERR_UNREACHABLE };

// ----- Pins -----
constexpr uint8_t P_UP = 2;
constexpr uint8_t P_DOWN = 3;
constexpr uint8_t P_LEFT = 4;
constexpr uint8_t P_RIGHT = 5;
constexpr uint8_t P_RE = 6;  // RESET || ENTER
constexpr uint8_t BUTTON_PINS[BTN_COUNT] = { P_UP, P_DOWN, P_LEFT, P_RIGHT, P_RE };

// ----- Timing and sizes -----
constexpr uint8_t SAMPLE_INTERVAL_MS = 2;
constexpr uint8_t MAP_COLS = 16;
constexpr uint8_t MAP_ROWS = 7;
constexpr uint8_t MAP_CELLS = MAP_COLS * MAP_ROWS;
constexpr uint8_t NAME_LEN = 8;
constexpr uint8_t TILE_SIZE = 8;          // game screen: 16 x 8 = 128 px, 7 x 8 = 56 px
constexpr uint8_t PREVIEW_X = 96;         // map select screen preview position
constexpr uint8_t PREVIEW_Y = 20;
constexpr uint8_t PREVIEW_CELL = 2;       // each preview tile is 2x2 pixels

// ----- Map data type -----
struct MapInfo {
  char name[NAME_LEN];
  char tiles[MAP_ROWS][MAP_COLS + 1];  // +1 for the '\0' at the end of each row string
};

// ----- Shared state (defined in sketch.ino) -----
extern Screen screen;
extern bool needRedraw;
extern uint8_t currentMap;
extern uint8_t coinCount;
