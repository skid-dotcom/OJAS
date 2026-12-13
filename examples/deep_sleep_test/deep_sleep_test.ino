/*
 * OJAS - Deep Sleep Test
 * Platform: ESP32
 * License: MIT
 * Status: Pending hardware validation
 */

#include <esp_sleep.h>

constexpr uint64_t SLEEP_TIME_SEC = 15;
constexpr uint32_t ACTIVE_TIME_MS = 5000;

RTC_DATA_ATTR int bootCount = 0;

void setup() {
  Serial.begin(115200);
  delay(500);

  bootCount++;

  Serial.println("OJAS - Deep Sleep Test");
  Serial.print("Boot count: ");
  Serial.println(bootCount);

  esp_sleep_wakeup_cause_t cause =
    esp_sleep_get_wakeup_cause();

  if (cause == ESP_SLEEP_WAKEUP_TIMER) {
    Serial.println("Wake-up cause: Timer");
  } else {
    Serial.println("Normal startup");
  }

  Serial.println("Device active for 5 seconds.");
  delay(ACTIVE_TIME_MS);

  esp_sleep_enable_timer_wakeup(
    SLEEP_TIME_SEC * 1000000ULL
  );

  Serial.println("Entering deep sleep for 15 seconds.");
  Serial.flush();

  esp_deep_sleep_start();
}

void loop() {
  // Not executed during deep sleep.
}
