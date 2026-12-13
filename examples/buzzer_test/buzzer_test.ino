/*
 * OJAS - Passive Buzzer Test
 * Platform: ESP32
 * Framework: Arduino ESP32 Core 3.x
 * License: MIT
 * Status: Pending hardware validation
 */

#define BUZZER_PIN 27

void playBeep(int frequency, int duration) {
  ledcWriteTone(BUZZER_PIN, frequency);
  delay(duration);
  ledcWriteTone(BUZZER_PIN, 0);
}

void setup() {
  Serial.begin(115200);

  if (!ledcAttach(BUZZER_PIN, 2000, 8)) {
    Serial.println("Buzzer initialization failed.");

    while (true) {
      delay(1000);
    }
  }

  Serial.println("OJAS - Passive Buzzer Test");
}

void loop() {
  // Set completion notification
  playBeep(2000, 200);

  delay(1000);

  // Rest timer completion notification
  for (int i = 0; i < 3; i++) {
    playBeep(2500, 150);
    delay(150);
  }

  delay(5000);
}
