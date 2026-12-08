
/*
  PROJECT 1: BUTTON-CONTROLLED LED SYSTEM
  Board: Arduino UNO

  Buttons:
  M = D2
  L = D3
  R = D4
  S = D5

  LEDs:
  M = D8
  L = D9
  R = D10
  S = D11

  Each button connects between its input pin and GND.
  Each LED must have a series current-limiting resistor.

  Behaviour:
  Press button = matching LED ON
  Release button = matching LED OFF
*/

const byte BUTTON_COUNT = 4;

const byte buttonPins[BUTTON_COUNT] = {2, 3, 4, 5};
const byte ledPins[BUTTON_COUNT] = {8, 9, 10, 11};
const char buttonNames[BUTTON_COUNT] = {'M', 'L', 'R', 'S'};

int lastRawState[BUTTON_COUNT] = {HIGH, HIGH, HIGH, HIGH};
int stableButtonState[BUTTON_COUNT] = {HIGH, HIGH, HIGH, HIGH};

unsigned long lastStateChangeTime[BUTTON_COUNT] = {0, 0, 0, 0};

const unsigned long debounceDelay = 35;

void setup() {
  Serial.begin(9600);

  for (byte i = 0; i < BUTTON_COUNT; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }

  Serial.println("Project 1: Button-Controlled LED System ready.");
}

void loop() {
  for (byte i = 0; i < BUTTON_COUNT; i++) {

    int rawReading = digitalRead(buttonPins[i]);

    if (rawReading != lastRawState[i]) {
      lastRawState[i] = rawReading;
      lastStateChangeTime[i] = millis();
    }

    if (millis() - lastStateChangeTime[i] >= debounceDelay) {

      if (rawReading != stableButtonState[i]) {
        stableButtonState[i] = rawReading;

        if (stableButtonState[i] == LOW) {
          Serial.print("BUTTON ");
          Serial.print(buttonNames[i]);
          Serial.println(" PRESSED");
        }
      }
    }

    digitalWrite(
      ledPins[i],
      stableButtonState[i] == LOW ? HIGH : LOW
    );
  }
}
