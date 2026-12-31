#pragma once

#include "config.h"

// True only in the loop when a button press starts (one time per press).
extern bool pressedNow[BTN_COUNT];

// Call once per loop(). Samples the buttons every SAMPLE_INTERVAL_MS.
void updateButtons();
