/*
 * OJAS - Push Button Test
 * Platform: ESP32
 * License: MIT
 * Status: Pending hardware validation
 */

#define BUTTON_PIN 32
#define DEBOUNCE_DELAY 50

bool stableState = HIGH;
bool lastReading = HIGH;

unsigned long lastDebounceTime = 0;
unsigned long pressCount = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  Serial.println("OJAS - Push Button Test");
}

void loop() {
  bool reading = digitalRead(BUTTON_PIN);

  if (reading != lastReading) {
    lastDebounceTime = millis();
  }

  if (millis() - lastDebounceTime > DEBOUNCE_DELAY) {

    if (reading != stableState) {
      stableState = reading;

      if (stableState == LOW) {
        pressCount++;

        Serial.print("Button pressed. Count: ");
        Serial.println(pressCount);
      } else {
        Serial.println("Button released.");
      }
    }
  }

  lastReading = reading;
}
