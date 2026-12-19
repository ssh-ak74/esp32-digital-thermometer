#include <Arduino.h>
#include <DHT.h>

#define DHTPIN 27
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

const int segments[] = {
  13, 14, 16, 17, 18, 19, 21, 22
};

const int digit1 = 25;
const int digit2 = 26;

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

int temperature = 0;

void setup() {
  for (int pin : segments) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }

  pinMode(digit1, OUTPUT);
  pinMode(digit2, OUTPUT);

  digitalWrite(digit1, HIGH);
  digitalWrite(digit2, HIGH);

  dht.begin();
}

void loop() {
  static unsigned long lastRead = 0;

  if (millis() - lastRead >= 2000) {
    lastRead = millis();

    float t = dht.readTemperature();

    if (!isnan(t) && t >= 0 && t <= 99) {
      temperature = (int)round(t);
    }
  }

  showDigit(temperature / 10, digit1);
  showDigit(temperature % 10, digit2);
}
