#include <Wire.h>
#include <U8g2lib.h>

#include "screen.h"
#include "maps.h"
#include "game.h"

U8G2_SSD1306_128X64_NONAME_1_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);

void initScreen() {
  display.begin();
}

static void drawPreview(const MapInfo* map) {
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

static void drawInfo(const MapInfo* map) {
  // The name lives in flash, so copy it to RAM before printing.
  char name[NAME_LEN];
  strcpy_P(name, map->name);

  char line[16];

  snprintf(line, sizeof(line), "MAP %u: %s", (unsigned int)(currentMap + 1), name);
  display.drawStr(0, 10, line);

  const MapError err = validateMap(map);
  if (err == MAP_OK) {
    snprintf(line, sizeof(line), "Coins: %u", (unsigned int)coinCount);
    display.drawStr(0, 22, line);
    display.drawStr(0, 34, "Size: 16x7");
    display.drawStr(0, 54, "RESET: START");
  } else {
    display.drawStr(0, 22, "INVALID MAP");
    if (err == MAP_ERR_COUNT) {
      snprintf(line, sizeof(line), "P:%u E:%u",
               (unsigned int)countTile(map, TILE_PLAYER),
               (unsigned int)countTile(map, TILE_EXIT));
      display.drawStr(0, 34, line);
    } else {
      display.drawStr(0, 34, errorText(err));
    }
    display.drawStr(0, 54, "Cannot start");
  }
}

// Draws the board and the player. Used by drawGame() and the quit dialog.
static void drawGameContent() {
  for (uint8_t row = 0; row < MAP_ROWS; row++) {
    for (uint8_t col = 0; col < MAP_COLS; col++) {
      const uint8_t x = col * TILE_SIZE;
      const uint8_t y = row * TILE_SIZE;

      switch (board[row][col]) {
        case TILE_WALL:
          display.drawBox(x, y, TILE_SIZE, TILE_SIZE);
          break;
        case TILE_COIN:
          display.drawBox(x + 3, y + 3, 2, 2);  // small dot
          break;
        case TILE_EXIT:
          if (coinsLeft == 0) {
            display.drawBox(x + 2, y + 2, 4, 4);  // bigger square, only when open
          }
          break;
        default:
          break;
      }
    }
  }

  display.drawFrame(playerCol * TILE_SIZE, playerRow * TILE_SIZE, TILE_SIZE, TILE_SIZE);
}

// Draws one dialog option. A selected option is shown as a filled box with inverted text.
static void drawOption(uint8_t x, uint8_t y, const char* text, bool selected) {
  if (selected) {
    display.setDrawColor(1);
    display.drawBox(x, y, 28, 12);
    display.setDrawColor(0);
  } else {
    display.setDrawColor(1);
  }
  display.drawStr(x + 6, y + 10, text);
  display.setDrawColor(1);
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

void drawGame() {
  display.firstPage();
  do {
    drawGameContent();
  } while (display.nextPage());
}

void drawQuitDialog(bool noSelected) {
  display.firstPage();
  do {
    drawGameContent();

    // Clear the area behind the dialog, then draw its frame.
    display.setDrawColor(0);
    display.drawBox(14, 14, 100, 36);
    display.setDrawColor(1);
    display.drawFrame(14, 14, 100, 36);

    display.setFont(u8g2_font_6x10_tr);
    display.drawStr(26, 27, "Quit game?");
    drawOption(28, 34, "YES", !noSelected);
    drawOption(72, 34, "NO", noSelected);
  } while (display.nextPage());
}

void drawWin() {
  display.firstPage();
  do {
    display.setFont(u8g2_font_6x10_tr);
    display.drawStr(40, 26, "YOU WIN!");
    display.drawStr(4, 50, "RESET: back to maps");
  } while (display.nextPage());
}
