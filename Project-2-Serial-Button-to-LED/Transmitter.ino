
/*
  PROJECT 2: SERIAL BUTTON-TO-LED SYSTEM
  TRANSMITTER CODE
  Board: Arduino UNO 1

  Buttons:
  M = D2
  L = D3
  R = D4
  S = D5

  Serial:
  D11 (TX) -> Receiver D10 (RX)
  GND -> GND

  Uppercase command = LED ON
  Lowercase command = LED OFF
*/

#include <SoftwareSerial.h>

// RX, TX
SoftwareSerial link(10, 11);

const byte BUTTON_COUNT = 4;

const byte buttonPins[BUTTON_COUNT] = {2, 3, 4, 5};
const char commands[BUTTON_COUNT] = {'M', 'L', 'R', 'S'};

int lastRawState[BUTTON_COUNT] = {HIGH, HIGH, HIGH, HIGH};
int stableButtonState[BUTTON_COUNT] = {HIGH, HIGH, HIGH, HIGH};

unsigned long lastStateChangeTime[BUTTON_COUNT] = {0, 0, 0, 0};

const unsigned long debounceDelay = 35;

void setup() {
  Serial.begin(9600);
  link.begin(9600);

  for (byte i = 0; i < BUTTON_COUNT; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
  }

  Serial.println("Project 2 transmitter ready.");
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

          // Send ON command
          link.write(commands[i]);

          Serial.print("Button ");
          Serial.print(commands[i]);
          Serial.println(" pressed - command sent.");

        } else {

          // Send OFF command
          char releaseCommand = commands[i] + ('a' - 'A');

          link.write(releaseCommand);

          Serial.print("Button ");
          Serial.print(commands[i]);
          Serial.println(" released - OFF command sent.");
        }
      }
    }
  }
}
