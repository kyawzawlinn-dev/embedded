# Arduino Keypad Calculator

This is my first Arduino project: a simple calculator on an Arduino Uno with a 4×4 keypad and a 16×2 I2C LCD. 
I built it to learn how keypads, LCD displays, and basic input handling work together.
Type a number, press an operator, type a second number, and press D to see the result. 
You can keep adding operators to chain calculations.

## Keys

| Key | Screen | Action |
|---|---|---|
| 0–9 | 0–9 | Enter a number (up to 7 digits each) |
| A | + | Add |
| B | - | Subtract |
| * | * | Multiply |
| # | / | Divide |
| D | = | Show the result |
| C | | Clear |

## Examples

- `1` `A` `1` `A` `1` `A` `1` `D` shows `4.00`.
- `9` `#` `0` `D` shows "Cannot divide 0".
- `9999999` `A` `9999999` `D` shows `19999998.00`.
- After a result, typing a digit starts a new calculation. Typing an operator continues from the result.

## Wiring

| Part | Pin | Arduino pin |
|---|---|---|
| LCD | GND | GND |
| LCD | VCC | 5V |
| LCD | SDA | A4 |
| LCD | SCL | A5 |
| Keypad | Rows 1–4 | 9, 8, 7, 6 |
| Keypad | Columns 1–4 | 5, 4, 3, 2 |

## Known limits

- Each number can have up to 7 digits.
- Results are rounded to about 7 significant digits. Large multiplications, such as `9999999 × 9999999`, may be slightly wrong in the last digits.
- Results always show two decimal places.
- Division by zero shows an error and clears the calculation.
- There is no decimal point key, so only whole numbers can be entered.
