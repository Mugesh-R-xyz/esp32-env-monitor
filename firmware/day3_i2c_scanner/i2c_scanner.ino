// Day 3, step 1: I2C scanner.
//
// Run this before any code that talks to an I2C device. It walks every
// address on the bus and prints the ones that answer, which separates a
// wiring problem from a code problem. On the MPU6050 it printed 0x68.

#include <Wire.h>

const int PIN_SDA = 21;
const int PIN_SCL = 22;

void setup() {
  Serial.begin(115200);
  delay(300);
  Wire.begin(PIN_SDA, PIN_SCL);
  Serial.println("I2C scan");
}

void loop() {
  int found = 0;
  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.print("Found 0x");
      if (addr < 16) Serial.print("0");
      Serial.println(addr, HEX);
      found++;
    }
  }
  if (found == 0) Serial.println("Nothing found");
  Serial.println("---");
  delay(3000);
}
