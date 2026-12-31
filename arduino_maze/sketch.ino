#include "config.h"
#include "buttons.h"
#include "maps.h"
#include "game.h"
#include "screen.h"

// Shared state. Declared extern in config.h.
Screen screen = SCREEN_SELECT;
bool needRedraw = true;
uint8_t currentMap = 0;
uint8_t coinCount = 0;
bool quitNoSelected = true;  // quit dialog starts on NO, so an accidental RESET is harmless

void setup() {
  Serial.begin(9600);

  for (uint8_t i = 0; i < BTN_COUNT; i++) {
    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
  }

  initScreen();
  coinCount = countCoins(MAPS[currentMap]);
}

void loop() {
  updateButtons();

  switch (screen) {
    case SCREEN_SELECT:
      if (pressedNow[BTN_UP] || pressedNow[BTN_LEFT]) {
        currentMap = (currentMap + MAP_COUNT - 1) % MAP_COUNT;
        coinCount = countCoins(MAPS[currentMap]);
        needRedraw = true;
      }
      if (pressedNow[BTN_DOWN] || pressedNow[BTN_RIGHT]) {
        currentMap = (currentMap + 1) % MAP_COUNT;
        coinCount = countCoins(MAPS[currentMap]);
        needRedraw = true;
      }
      if (pressedNow[BTN_RE] && validateMap(MAPS[currentMap]) == MAP_OK) {
        loadBoard(MAPS[currentMap]);
        screen = SCREEN_GAME;
        needRedraw = true;
      }
      break;

    case SCREEN_GAME:
      if (pressedNow[BTN_UP])    tryMove(0, -1);
      if (pressedNow[BTN_DOWN])  tryMove(0, 1);
      if (pressedNow[BTN_LEFT])  tryMove(-1, 0);
      if (pressedNow[BTN_RIGHT]) tryMove(1, 0);
      if (pressedNow[BTN_RE]) {
        screen = SCREEN_QUIT;
        quitNoSelected = true;
        needRedraw = true;
      }
      break;

    case SCREEN_QUIT:
      if (pressedNow[BTN_LEFT]) {    // left = YES
        quitNoSelected = false;
        needRedraw = true;
      }
      if (pressedNow[BTN_RIGHT]) {   // right = NO
        quitNoSelected = true;
        needRedraw = true;
      }
      if (pressedNow[BTN_RE]) {      // RESET confirms the highlighted option
        screen = quitNoSelected ? SCREEN_GAME : SCREEN_SELECT;
        needRedraw = true;
      }
      break;

    case SCREEN_WIN:
      if (pressedNow[BTN_RE]) {
        screen = SCREEN_SELECT;
        needRedraw = true;
      }
      break;
  }

  if (needRedraw) {
    needRedraw = false;
    switch (screen) {
      case SCREEN_SELECT: drawMapSelect(); break;
      case SCREEN_GAME:   drawGame();      break;
      case SCREEN_WIN:    drawWin();       break;
      case SCREEN_QUIT:   drawQuitDialog(quitNoSelected); break;
    }
  }
}
