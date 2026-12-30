#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

const byte ROWS = 4;
const byte COLS = 4;
String first = "";
String second = "";
char op = 0;
bool justCalculated = false;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

LiquidCrystal_I2C lcd(0x27, 16, 2);

void onScreen(String text){
  while(text.length() < 16){
    text += ' ';
  }
  lcd.setCursor(0,1);
  lcd.print(text.substring(0, 16));
}

void showExpression(){
  String opText = "";
  if (op == 'A') {
    opText = "+";
  } else if (op == 'B') {
    opText = "-";
  } else if (op == '*') {
    opText = "*";
  } else if (op == '#') {
    opText = "/";
  }
  onScreen(first + opText + second);
}

void clearAll(){
first = "";
second = "";
op = 0;
justCalculated = false;
}

void calculate(){
  
  if (first.length() == 0 || second.length() == 0 || op == 0){
    return;
  }
  
  float a = first.toFloat();
  float b = second.toFloat();
  float result = 0;

  if (op == 'A') {
    result = a + b;
  } else if (op == 'B') {
    result = a - b;
  } else if (op == '*') {
    result = a * b;
  } else if (op == '#') {
    if (b == 0) {
      clearAll();
      onScreen("Cannot divide 0");
      return;
    }
    result = a / b;
  }
  clearAll();
  onScreen(String(result, 2));
  first = String(result);
  justCalculated = true;
}

void setup() {
  
  lcd.init();
  lcd.backlight();
  lcd.print("Calculator:");
  onScreen("");
}

void loop() {
  
  char key = keypad.getKey();
  
  if (!key) {
    return;
  }
  if (key == 'C') {
    clearAll();
    onScreen("");
  }
  else if (isDigit(key)) {
    if (justCalculated && op == 0) {
      first = "";
    }
    justCalculated = false;
    if (op == 0) {
      if (first.length() < 7) {
        first += key;
      }
    }
    else {
      if (second.length() < 7) {
        second += key;
      }
    }
    showExpression();
  }
  else if (key == 'A' || key == 'B' || key == '*' || key == '#') {
    if (first.length() == 0) {
      return;
    }
    if (op != 0 && second.length() > 0) {
      calculate();
    }
    if (first.length() > 0) {
      op = key;
      showExpression();
    }
  }
  else if (key == 'D'){
    calculate();
  }
}
