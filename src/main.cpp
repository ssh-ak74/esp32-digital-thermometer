#include <Arduino.h>

const int segments[] = {
  13, 14, 16, 17, 18, 19, 21, 22
};

const int digit1 = 25;
const int digit2 = 26;

// Segment order: A B C D E F G DP
const byte numbers[] = {
  0b11111100, // 0
  0b01100000, // 1
  0b11011010, // 2
  0b11110010, // 3
  0b01100110, // 4
  0b10110110, // 5
  0b10111110, // 6
  0b11100000, // 7
  0b11111110, // 8
  0b11110110  // 9
};

void showDigit(int number, int commonPin) {
  digitalWrite(digit1, HIGH);
  digitalWrite(digit2, HIGH);

  for (int i = 0; i < 7; i++) {
    digitalWrite(segments[i],
      (numbers[number] & (0x80 >> i)) ? HIGH : LOW);
  }

  digitalWrite(segments[7], LOW);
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
  showDigit(1, digit1);
  showDigit(2, digit2);
}
