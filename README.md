# OJAS
### Open-Source Smart Fitness & Yoga Assistant

![Platform](https://img.shields.io/badge/Platform-ESP32-blue)
![Language](https://img.shields.io/badge/Language-C%2B%2B-orange)
![Framework](https://img.shields.io/badge/Framework-Arduino-00979D)
![License](https://img.shields.io/badge/License-MIT-green)
![Status](https://img.shields.io/badge/Status-In%20Development-yellow)

## Overview

OJAS is an open-source, ESP32-based embedded system designed to provide an affordable, customizable, and accessible personal fitness and yoga assistant.

The project aims to integrate workout management, exercise tracking, physiological sensing, web-based interaction, and energy-efficient operation into a compact standalone device using widely available electronic components.

Originally developed as an Electrical Engineering embedded systems project in Indonesia, OJAS aims to become an educational resource for students, makers, and independent developers.

## Project Objectives

- Develop an affordable alternative to proprietary fitness devices.
- Simplify workout tracking and rest time management.
- Support structured gym and yoga routines.
- Explore real-time physiological sensor integration.
- Implement energy-efficient embedded firmware.
- Provide reusable and well-documented open-source resources.

## Planned Features

### Gym Mode

- Push, Pull, and Leg workout routines.
- Configurable exercise selection.
- Weight and repetition logging.
- Automatic rest timer between sets.
- Manual exercise transitions.
- Workout volume calculation.
- Audible notifications.

### Yoga Mode

- Vinyasa, Hatha, and Power Yoga routines.
- Configurable static pose duration.
- Manual transitions between dynamic poses.
- Hybrid automatic and manual timing.
- Audible transition notifications.

### Sensor Integration

- MAX30102 optical sensor integration.
- Experimental heart rate monitoring.
- Real-time sensor data visualization.

### Web Interface

- ESP32-hosted web interface.
- Smartphone and desktop accessibility.
- Browser-based device configuration.
- Custom workout and timer settings.

### Power Management

- ESP32 deep sleep implementation.
- Energy-efficient firmware design.
- Idle-state power optimization.

## Hardware Components

| Component | Purpose |
| --- | --- |
| ESP32 DevKit | Main microcontroller |
| 0.96-inch I2C OLED | Device display |
| MAX30102 | Optical physiological sensor |
| Passive buzzer module | Audible notifications |
| Push buttons | Physical user interaction |
| Resistors | Circuit configuration |
| Breadboard | Hardware prototyping |
| Jumper wires | Electrical connections |
| USB cable | Programming and power supply |

## Software and Technologies

- Arduino IDE
- C/C++
- ESP32 Arduino Framework
- I2C Communication
- Wi-Fi Communication
- HTML, CSS, and JavaScript
- ESP32 WebServer
- LittleFS
- ESP32 Deep Sleep API

## Proposed System Architecture

```mermaid
flowchart TD
    A[User] --> B[Push Buttons]
    A --> C[Web Interface]
    B --> D[ESP32]
    C <--> D
    E[MAX30102 Sensor] --> D
    D --> F[OLED Display]
    D --> G[Passive Buzzer]
    D <--> H[Workout Data Storage]
    D --> I[Power Management]
```

## Planned Repository Structure

```text
OJAS/
├── firmware/
├── hardware/
├── web/
├── docs/
├── examples/
├── tests/
├── README.md
├── ROADMAP.md
├── CONTRIBUTING.md
├── .gitignore
└── LICENSE
```

## Development Roadmap

### Phase 1 - Hardware and Environment Setup

- [x] Define project objectives
- [x] Select hardware components
- [x] Prepare Arduino development environment
- [x] Initialize GitHub repository
- [ ] Assemble and validate hardware
- [ ] Test individual peripherals

### Phase 2 - Core Firmware Development

- [ ] OLED display integration
- [ ] Push button handling
- [ ] Buzzer integration
- [ ] MAX30102 sensor integration
- [ ] Device navigation system

### Phase 3 - Application Features

- [ ] Gym Mode
- [ ] Yoga Mode
- [ ] Workout logging
- [ ] Workout volume calculation
- [ ] Web-based interface

### Phase 4 - Optimization and Documentation

- [ ] Deep sleep implementation
- [ ] Firmware optimization
- [ ] Integration testing
- [ ] Hardware wiring documentation
- [ ] User and developer guides
- [ ] Initial public release

## Open-Source Vision

OJAS aims to lower the barrier to embedded systems development by providing accessible hardware designs, reusable firmware, and reproducible implementation examples.

The long-term goal is to support students, educators, hobbyists, and developers interested in ESP32, IoT, wearable technology, and personal fitness applications.

## Contributing

OJAS is currently in its early development stage.

Feedback, technical suggestions, bug reports, documentation improvements, and future code contributions are welcome.

Contribution guidelines will be added as the project matures.

## Disclaimer

OJAS is an educational and experimental embedded systems project.

It is not a certified medical device and is not intended for medical diagnosis, treatment, or clinical monitoring.

## License

This project is licensed under the MIT License.

See the [LICENSE](LICENSE) file for details.
