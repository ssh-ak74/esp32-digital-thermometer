#include <Arduino.h>

const int segments[] = {
  13, 14, 16, 17, 18, 19, 21
};

const int digit1 = 25;
const int digit2 = 26;

void showEight(int commonPin) {
  digitalWrite(digit1, HIGH);
  digitalWrite(digit2, HIGH);

  for (int pin : segments) {
    digitalWrite(pin, HIGH);
  }

  digitalWrite(commonPin, LOW);
  delay(5);
  digitalWrite(commonPin, HIGH);
}

void setup() {
  for (int pin : segments) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }

  pinMode(digit1, OUTPUT);
  pinMode(digit2, OUTPUT);

  digitalWrite(digit1, HIGH);
  digitalWrite(digit2, HIGH);
}

void loop() {
  showEight(digit1);
  showEight(digit2);
}
