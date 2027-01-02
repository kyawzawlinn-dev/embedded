# Arduino Maze

A small maze game for an Arduino Uno with a 128×64 OLED and five buttons.
Collect every coin, then step on the exit to win.

It runs on an Arduino Uno with only 2 KB of RAM: maps are stored in flash memory, and the game uses fixed-size arrays with no dynamic memory allocation.

## Hardware

- Arduino Uno
- SSD1306 OLED 128×64, I2C (SDA → A4, SCL → A5)
- 5 buttons, each one leg to its pin and the other leg to GND

| Pin | Button |
|-----|--------|
| 2   | UP     |
| 3   | DOWN   |
| 4   | LEFT   |
| 5   | RIGHT  |
| 6   | RESET  |

## Controls

| Screen      | Button        | Action                          |
|-------------|---------------|---------------------------------|
| Map select  | LEFT / UP     | Previous map                    |
| Map select  | RIGHT / DOWN  | Next map                        |
| Map select  | RESET         | Start the map (valid maps only) |
| Game        | UP/DOWN/LEFT/RIGHT | Move                       |
| Game        | RESET         | Open the quit dialog            |
| Quit dialog | LEFT          | Choose YES                      |
| Quit dialog | RIGHT         | Choose NO (default)             |
| Quit dialog | RESET         | Confirm the choice              |
| Win screen  | RESET         | Back to map select              |

## Files

- `sketch.ino` – setup and main loop
- `config.h` – pins, sizes, enums, map type
- `buttons.h/.cpp` – button reading and debounce
- `maps.h/.cpp` – map data and map checks
- `game.h/.cpp` – game board and movement
- `screen.h/.cpp` – OLED drawing

## Map format

A map is 16 columns × 7 rows. Each row is a 16-character string:

| Character | Meaning                          |
|-----------|----------------------------------|
| `1`       | Wall                             |
| `0`       | Floor                            |
| `P`       | Player start (exactly 1)         |
| `C`       | Coin (at least 1)                |
| `E`       | Exit (exactly 1)                 |

Rules every map must follow:

1. Exactly one `P` and one `E`.
2. The whole border is walls (`1`).
3. At least one coin.
4. The player can reach every coin and the exit.

A map that breaks a rule shows `INVALID MAP` on the select screen and can't be started.

## Adding a map

1. In `maps.cpp`, add a new map after the others:

```cpp
const MapInfo MAP_NAME PROGMEM = { "NAME", {
  "1111111111111111",
  "1P00000000000001",
  "1011110111101101",
  "1000000000C00001",
  "1011101111101101",
  "100000000000CE01",
  "1111111111111111",
}};
```

2. Add it to the list in `maps.cpp`:

```cpp
const MapInfo* const MAPS[MAP_COUNT] = { &MAP_EASY, &MAP_OPEN, &MAP_NAME };
```

3. Change `MAP_COUNT` in `maps.h` to the new number of maps.

The name can be up to 7 characters. Each row must be exactly 16 characters.
