/*
  PROJECT 2: SERIAL BUTTON-TO-LED SYSTEM
  RECEIVER CODE
  Board: Arduino UNO 2

  Serial:
  D10 (RX) receives from Transmitter D11 (TX).
  GND connects to Transmitter GND.

  LEDs:
  M = D4
  L = D5
  R = D6
  S = D7

  Uppercase commands = LED ON
  Lowercase commands = LED OFF
*/

#include <SoftwareSerial.h>

// RX, TX
SoftwareSerial link(10, 11);

const byte LED_COUNT = 4;

const byte ledPins[LED_COUNT] = {4, 5, 6, 7};
const char commands[LED_COUNT] = {'M', 'L', 'R', 'S'};

void setup() {
  Serial.begin(9600);
  link.begin(9600);

  for (byte i = 0; i < LED_COUNT; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }

  Serial.println("Project 2 receiver ready.");
}

void loop() {

  while (link.available() > 0) {

    char receivedCommand = link.read();
    bool commandRecognised = false;

    for (byte i = 0; i < LED_COUNT; i++) {

      if (receivedCommand == commands[i]) {

        digitalWrite(ledPins[i], HIGH);
        commandRecognised = true;

        Serial.print("Received ");
        Serial.print(receivedCommand);
        Serial.println(": matching LED ON.");

        break;
      }

      char offCommand = commands[i] + ('a' - 'A');

      if (receivedCommand == offCommand) {

        digitalWrite(ledPins[i], LOW);
        commandRecognised = true;

        Serial.print("Received ");
        Serial.print(receivedCommand);
        Serial.println(": matching LED OFF.");

        break;
      }
    }

    if (!commandRecognised) {
      Serial.print("Unknown command received: ");
      Serial.println(receivedCommand);
    }
  }
}
