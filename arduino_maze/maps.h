#pragma once

#include "config.h"

constexpr uint8_t MAP_COUNT = 6;

// All maps live in flash (PROGMEM). Defined in maps.cpp.
extern const MapInfo* const MAPS[MAP_COUNT];

// Read one tile from a map stored in flash.
char tileAt(const MapInfo* map, uint8_t col, uint8_t row);

uint8_t countTile(const MapInfo* map, char wanted);
uint8_t countCoins(const MapInfo* map);

// Checks all the map rules. Returns MAP_OK or the first error found.
MapError validateMap(const MapInfo* map);

// Short message for the select screen.
const char* errorText(MapError e);
