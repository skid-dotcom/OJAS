/*
 * OJAS - MAX30102 Sensor Test
 * Platform: ESP32
 * License: MIT
 * Status: Pending hardware validation
 *
 * Required library:
 * SparkFun MAX3010x Pulse and Proximity Sensor Library
 *
 * This example reads raw optical sensor data.
 * It is not intended for medical measurement.
 */

#include <Wire.h>
#include "MAX30105.h"

#define SDA_PIN 21
#define SCL_PIN 22

MAX30105 particleSensor;

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);

  Serial.println("OJAS - MAX30102 Test");

  if (!particleSensor.begin(Wire, I2C_SPEED_STANDARD)) {
    Serial.println("MAX30102 not detected.");

    while (true) {
      delay(1000);
    }
  }

  // Red and infrared LED mode
  particleSensor.setup(
    0x1F,
    4,
    2,
    100,
    411,
    4096
  );

  Serial.println("MAX30102 initialized.");
}

void loop() {
  uint32_t redValue = particleSensor.getRed();
  uint32_t irValue = particleSensor.getIR();

  Serial.print("RED:");
  Serial.print(redValue);

  Serial.print("\tIR:");
  Serial.println(irValue);

  delay(100);
}
