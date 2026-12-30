#include <Arduino.h>
#include <avr/pgmspace.h>
#include <Wire.h>
#include <U8g2lib.h>

enum Button : uint8_t { BTN_UP, BTN_DOWN, BTN_LEFT, BTN_RIGHT, BTN_RE, BTN_COUNT};
enum Tile : char { TILE_FLOOR = '0', TILE_WALL = '1', TILE_PLAYER = 'P', TILE_COIN = 'C', TILE_EXIT = 'E'};

constexpr uint8_t P_UP = 2;
constexpr uint8_t P_DOWN = 3;
constexpr uint8_t P_LEFT = 4;
constexpr uint8_t P_RIGHT = 5;
constexpr uint8_t P_RE = 6; // RESET || ENTER
constexpr uint8_t BUTTON_PINS[BTN_COUNT] = {P_UP, P_DOWN, P_LEFT, P_RIGHT, P_RE};
constexpr uint8_t SAMPLE_INTERVAL_MS = 2;
constexpr uint8_t MAP_COLS = 16;
constexpr uint8_t MAP_ROWS = 7;
constexpr uint8_t NAME_LEN = 8;
constexpr uint8_t MAP_CELLS = MAP_COLS * MAP_ROWS;
constexpr uint8_t PREVIEW_X = 96;
constexpr uint8_t PREVIEW_Y = 20;
constexpr uint8_t PREVIEW_CELL = 2;  // each map tile is 2x2 pixels in the preview

uint8_t history[BTN_COUNT] = {0};
bool stablePressed[BTN_COUNT] = {false};
bool pressedNow[BTN_COUNT] = {false}; // true only in the loop when a press starts
uint32_t lastSampleMS = 0;
uint8_t coinCount = 0;

struct MapInfo {
  char name[NAME_LEN];
  char tiles[MAP_ROWS][MAP_COLS];
};

void updateButtons() {
    for (uint8_t i = 0; i < BTN_COUNT; i++) {
        pressedNow[i] = false;
    }

    const uint32_t now = millis();
    if (now - lastSampleMS < SAMPLE_INTERVAL_MS) {
        return;
    }
    lastSampleMS = now;

    for (uint8_t i = 0; i < BTN_COUNT; i++) {
        const bool pressedRAW = (digitalRead(BUTTON_PINS[i]) == LOW);
        history[i] = (history[i] << 1) | (pressedRAW ? 1 : 0);

        if (history[i] == 0xFF && !stablePressed[i]) {
            stablePressed[i] = true;
            pressedNow[i] = true;
        } else if (history[i] == 0x00 && stablePressed[i])
        {
            stablePressed[i] = false;
        }
    }
}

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

const MapInfo* const MAPS[] = {&MAP_EASY};
constexpr uint8_t MAP_COUNT = 1;
uint8_t currentMap = 0;
uint8_t itemCount = 0;

char tileAt(const MapInfo* map, uint8_t col, uint8_t row) {
    return pgm_read_byte(&map->tiles[row][col]);
}

uint8_t countCoins(const MapInfo* map) {
  uint8_t count = 0;
  for (uint8_t row = 0; row < MAP_ROWS; row++) {
    for (uint8_t col = 0; col < MAP_COLS; col++) {
      if (tileAt(map, col, row) == TILE_COIN) {
        count++;
      }
    }
  }
  return count;
}

U8G2_SSD1306_128X64_NONAME_1_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);

void drawPreview(const MapInfo* map) {
  for (uint8_t row = 0; row < MAP_ROWS; row++) {
    for (uint8_t col = 0; col < MAP_COLS; col++) {
      const uint8_t x = PREVIEW_X + col * PREVIEW_CELL;
      const uint8_t y = PREVIEW_Y + row * PREVIEW_CELL;

      switch (tileAt(map, col, row)) {
        case TILE_WALL:
          display.drawBox(x, y, PREVIEW_CELL, PREVIEW_CELL);
          break;
        case TILE_COIN:
          display.drawPixel(x, y);
          break;
        case TILE_EXIT:
          display.drawPixel(x + 1, y + 1);
          break;
        default:
          break;
      }
    }
  }
}

void drawInfo(const MapInfo* map) {
  // The name lives in flash, so copy it to RAM before printing.
  char name[NAME_LEN];
  strcpy_P(name, map->name);

  char line[16];

  snprintf(line, sizeof(line), "MAP %u: %s", (unsigned int)(currentMap + 1), name);
  display.drawStr(0, 10, line);

  snprintf(line, sizeof(line), "Coins: %u", (unsigned int)coinCount);
  display.drawStr(0, 22, line);

  display.drawStr(0, 34, "Size: 16x7");
  display.drawStr(0, 54, "RESET: START");
}

void drawMapSelect() {
  const MapInfo* map = MAPS[currentMap];

  display.firstPage();
  do {
    display.setFont(u8g2_font_5x7_tr);
    drawInfo(map);
    drawPreview(map);
  } while (display.nextPage());
}

void setup() {
  Serial.begin(9600);

  for (uint8_t i = 0; i < BTN_COUNT; i++) {
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
  }

  display.begin();
  coinCount = countCoins(MAPS[currentMap]);
}

void loop() {
  updateButtons();

  if (pressedNow[BTN_UP]) {
    currentMap = (currentMap + MAP_COUNT - 1) % MAP_COUNT;
    coinCount = countCoins(MAPS[currentMap]);
  }
  if (pressedNow[BTN_DOWN]) {
    currentMap = (currentMap + 1) % MAP_COUNT;
    coinCount = countCoins(MAPS[currentMap]);
  }
  if (pressedNow[BTN_RE]) {
    char name[NAME_LEN];
    strcpy_P(name, MAPS[currentMap]->name);

    Serial.print(F("Start map: "));
    Serial.println(name);
  }

  drawMapSelect();
}
