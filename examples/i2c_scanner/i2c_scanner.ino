/*
 * OJAS - I2C Scanner
 * Project: Smart Fitness & Yoga Assistant
 * Platform: ESP32
 * Framework: Arduino
 * License: MIT
 * Status: Pending hardware validation
 *
 * Purpose:
 * Detect I2C devices connected to the ESP32,
 * including the OLED display and MAX30102 sensor.
 */

#include <Wire.h>

#define SDA_PIN 21
#define SCL_PIN 22

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);

  delay(1000);

  Serial.println();
  Serial.println("========================");
  Serial.println("OJAS - I2C Scanner");
  Serial.println("========================");
}

void loop() {
  byte error;
  int deviceCount = 0;

  Serial.println("Scanning I2C bus...");

  for (byte address = 1; address < 127; address++) {
    Wire.beginTransmission(address);
    error = Wire.endTransmission();

    if (error == 0) {
      Serial.print("I2C device found at 0x");

      if (address < 16) {
        Serial.print("0");
      }

      Serial.println(address, HEX);
      deviceCount++;
    }
  }

  if (deviceCount == 0) {
    Serial.println("No I2C devices found.");
  } else {
    Serial.print("Total devices detected: ");
    Serial.println(deviceCount);
  }

  Serial.println("------------------------");

  delay(5000);
}
