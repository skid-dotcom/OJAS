/*
 * OJAS - OLED Display Test
 * Platform: ESP32
 * License: MIT
 * Status: Pending hardware validation
 *
 * Required libraries:
 * Adafruit GFX Library
 * Adafruit SSD1306
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SDA_PIN 21
#define SCL_PIN 22

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDRESS 0x3C
#define OLED_RESET -1

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);

  Wire.beginTransmission(OLED_ADDRESS);

  if (Wire.endTransmission() != 0) {
    Serial.println("OLED not detected.");
    while (true) {
      delay(1000);
    }
  }

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS,
        true,
        false)) {
    Serial.println("OLED initialization failed.");
    while (true) {
      delay(1000);
    }
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(3);
  display.setCursor(28, 5);
  display.println("OJAS");

  display.setTextSize(1);
  display.setCursor(13, 35);
  display.println("Fitness & Yoga");

  display.setCursor(19, 50);
  display.println("OLED Test OK");

  display.display();

  Serial.println("OLED test initialized.");
}

void loop() {
  delay(1000);
}
