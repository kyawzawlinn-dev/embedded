#include "buttons.h"

static uint8_t history[BTN_COUNT] = {0};
static bool stablePressed[BTN_COUNT] = {false};
bool pressedNow[BTN_COUNT] = {false};
static uint32_t lastSampleMS = 0;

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
    } else if (history[i] == 0x00 && stablePressed[i]) {
      stablePressed[i] = false;
    }
  }
}
