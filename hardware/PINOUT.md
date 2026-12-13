# OJAS Hardware Pin Configuration

## Microcontroller

ESP32 DevKit

## Proposed GPIO Assignment

| Component | Signal | ESP32 GPIO |
| --- | --- | --- |
| OLED Display | SDA | GPIO 21 |
| OLED Display | SCL | GPIO 22 |
| MAX30102 | SDA | GPIO 21 |
| MAX30102 | SCL | GPIO 22 |
| Push Button | Digital Input | GPIO 32 |
| Passive Buzzer | PWM Output | GPIO 27 |

## I2C Address Configuration

| Device | Expected Address |
| --- | --- |
| SSD1306 OLED | 0x3C or 0x3D |
| MAX30102 | 0x57 |

## Hardware Design Notes

- The OLED and MAX30102 share the I2C bus.
- The push button uses the internal pull-up resistor.
- The passive buzzer uses PWM-based tone generation.
- All interconnected modules require a common ground.
- ESP32 GPIO operates at 3.3 V logic levels.
- Module supply voltages and signal compatibility must
  be verified before hardware connection.

## Validation Status

The proposed pin assignments are preliminary.
Final wiring configurations will be confirmed
during physical hardware testing.
