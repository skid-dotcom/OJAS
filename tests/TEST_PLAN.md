# OJAS Test Plan

## Objective

Validate individual hardware peripherals and software
modules before full system integration.

## Hardware Validation

| Test ID | Test | Expected Result | Status |
| --- | --- | --- | --- |
| HW-01 | I2C Scanner | Connected devices detected | Pending |
| HW-02 | OLED Display | Text displayed correctly | Pending |
| HW-03 | Push Button | One event per button press | Pending |
| HW-04 | Passive Buzzer | Audible tone generated | Pending |
| HW-05 | MAX30102 | Raw red and IR data received | Pending |

## Software Validation

| Test ID | Test | Expected Result | Status |
| --- | --- | --- | --- |
| SW-01 | Set counter | Four sets per exercise | Pending |
| SW-02 | Set rest timer | 90-second countdown | Pending |
| SW-03 | Exercise rest timer | 195-second countdown | Pending |
| SW-04 | Pause and resume | Remaining time preserved | Pending |
| SW-05 | Manual transition | Next exercise starts on command | Pending |
| SW-06 | Session reset | Initial state restored | Pending |
| SW-07 | Web server | Browser displays device status | Pending |
| SW-08 | Deep sleep | Timer-based wake-up succeeds | Pending |

## Test Environment

- ESP32 DevKit
- Arduino IDE
- Serial Monitor
- Physical hardware peripherals
- Smartphone web browser

## Validation Policy

Test results must reflect actual hardware observations.

Untested implementations must not be described as
validated or production-ready.

Failed tests will be documented and investigated
before system integration.
