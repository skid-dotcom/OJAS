/*
 * OJAS - Initial Main Firmware
 * Version: 0.1.0-dev
 * Platform: ESP32
 * License: MIT
 * Status: Experimental, pending validation
 *
 * Initial implementation:
 * - Gym session state machine
 * - Four sets per exercise
 * - Non-blocking rest timer
 * - Pause and resume
 * - Manual exercise transition
 *
 * Serial commands:
 * S = Complete current set
 * P = Pause or resume timer
 * N = Start next exercise
 * R = Reset session
 */

#include <Arduino.h>

constexpr uint8_t TOTAL_SETS = 4;
constexpr uint32_t SET_REST_MS = 90000UL;
constexpr uint32_t EXERCISE_REST_MS = 195000UL;

enum GymState {
  WORKOUT,
  SET_REST,
  EXERCISE_REST,
  NEXT_EXERCISE
};

GymState state = WORKOUT;

uint8_t currentSet = 1;
uint32_t currentExercise = 1;

uint32_t remainingTime = 0;
uint32_t lastTick = 0;
uint32_t lastDisplay = 0;

bool paused = false;

void startTimer(uint32_t duration, GymState nextState) {
  remainingTime = duration;
  lastTick = millis();
  lastDisplay = millis();
  paused = false;
  state = nextState;
}

void showWorkout() {
  Serial.print("Exercise ");
  Serial.print(currentExercise);
  Serial.print(" | Set ");
  Serial.print(currentSet);
  Serial.print("/");
  Serial.println(TOTAL_SETS);
}

void completeSet() {
  if (state != WORKOUT) {
    Serial.println("Cannot complete set in current state.");
    return;
  }

  Serial.print("Set completed: ");
  Serial.println(currentSet);

  if (currentSet < TOTAL_SETS) {
    startTimer(SET_REST_MS, SET_REST);
    Serial.println("Rest for 90 seconds.");
  } else {
    startTimer(EXERCISE_REST_MS, EXERCISE_REST);
    Serial.println("Exercise complete.");
    Serial.println("Rest for 195 seconds.");
  }
}

void updateTimer() {
  if (state != SET_REST && state != EXERCISE_REST) {
    return;
  }

  uint32_t now = millis();

  if (paused) {
    lastTick = now;
    return;
  }

  uint32_t elapsed = now - lastTick;
  lastTick = now;

  if (elapsed >= remainingTime) {
    remainingTime = 0;
  } else {
    remainingTime -= elapsed;
  }

  if (remainingTime == 0) {
    Serial.println("Rest complete.");

    if (state == SET_REST) {
      currentSet++;
      state = WORKOUT;
      showWorkout();
    } else {
      state = NEXT_EXERCISE;
      Serial.println("Press N for next exercise.");
    }

    return;
  }

  if (now - lastDisplay >= 1000) {
    lastDisplay = now;

    Serial.print("Remaining: ");
    Serial.print((remainingTime + 999UL) / 1000UL);
    Serial.println(" seconds");
  }
}

void togglePause() {
  if (state != SET_REST && state != EXERCISE_REST) {
    return;
  }

  paused = !paused;
  lastTick = millis();

  Serial.println(paused ? "Timer paused." : "Timer resumed.");
}

void nextExercise() {
  if (state != NEXT_EXERCISE) {
    Serial.println("Finish the current exercise and rest.");
    return;
  }

  currentExercise++;
  currentSet = 1;
  state = WORKOUT;

  showWorkout();
}

void resetSession() {
  currentExercise = 1;
  currentSet = 1;
  remainingTime = 0;
  paused = false;
  state = WORKOUT;

  Serial.println("Session reset.");
  showWorkout();
}

void handleCommands() {
  while (Serial.available()) {
    char command = Serial.read();

    switch (command) {
      case 'S':
      case 's':
        completeSet();
        break;

      case 'P':
      case 'p':
        togglePause();
        break;

      case 'N':
      case 'n':
        nextExercise();
        break;

      case 'R':
      case 'r':
        resetSession();
        break;

      default:
        break;
    }
  }
}

void setup() {
  Serial.begin(115200);

  Serial.println("==========================");
  Serial.println("OJAS Firmware v0.1.0-dev");
  Serial.println("Smart Fitness & Yoga Assistant");
  Serial.println("==========================");

  Serial.println("S: Complete set");
  Serial.println("P: Pause / Resume");
  Serial.println("N: Next exercise");
  Serial.println("R: Reset session");

  showWorkout();
}

void loop() {
  updateTimer();
  handleCommands();
}
