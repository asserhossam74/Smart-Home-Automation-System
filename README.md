# Smart Home Automation System

A comprehensive embedded systems project that automates home control based on environmental conditions using the ATmega32 microcontroller.

## Table of Contents

* [Overview](#overview)
* [Features](#features)
* [Tech Stack](#tech-stack)
* [Architecture](#architecture)
* [Project Structure](#project-structure)
* [Getting Started](#getting-started)
* [Pin Configuration](#pin-configuration)
* [Driver Specifications](#driver-specifications)
* [Screenshots](#screenshots)
* [Connect With Me](#connect-with-me)

---

## Overview

This smart home automation system monitors environmental conditions and automatically adjusts lighting, fan speed, and safety alerts in real-time. The system utilizes multiple sensors to detect temperature, light intensity, and fire hazards, providing an intelligent and responsive home environment.

The project demonstrates practical implementation of embedded systems concepts including ADC interfacing, PWM motor control, sensor integration, and real-time display management using a layered architecture approach.

---

## Features

**Automatic Lighting Control**

The system intelligently controls three LEDs based on ambient light conditions detected by the LDR sensor:

- Intensity less than 15%: All LEDs (Red, Green, Blue) turn ON
- Intensity 16-50%: Red and Green LEDs turn ON
- Intensity 51-70%: Only Red LED turns ON
- Intensity greater than 70%: All LEDs turn OFF

**Adaptive Fan Speed Control**

Fan speed automatically adjusts based on room temperature using PWM control:

- Temperature greater than or equal to 40°C: Fan runs at 100% speed
- Temperature 35°C to 39°C: Fan runs at 75% speed
- Temperature 30°C to 34°C: Fan runs at 50% speed
- Temperature 25°C to 29°C: Fan runs at 25% speed
- Temperature below 25°C: Fan turns OFF

**Fire Detection and Alert System**

The flame sensor continuously monitors for fire hazards. When fire is detected:

- LCD displays "Critical alert!" message
- Buzzer activates immediately
- System remains in alert mode until fire is no longer detected

**Real-Time LCD Display**

The 16x2 LCD provides continuous system status updates:

- Row 1: Fan status ("FAN is ON" or "FAN is OFF")
- Row 2: Current temperature and light intensity ("Temp=40C LDR=97%")

---

## Tech Stack

**Hardware Components:**
- ATmega32 Microcontroller (16 MHz)
- LM35 Temperature Sensor
- LDR (Light Dependent Resistor)
- Flame Sensor
- 16x2 LCD Display (8-bit mode)
- DC Motor with H-Bridge (L293D)
- LEDs (Red, Green, Blue)
- Buzzer
- Oscilloscope (for testing and verification)

**Software & Tools:**
- AVR GCC Compiler
- Proteus 8 Professional (for simulation)
- Embedded C Programming
- ADC (Analog-to-Digital Converter)
- PWM (Pulse Width Modulation)

---

## Architecture

The project follows a layered architecture pattern to ensure modularity, maintainability, and code reusability:

### MCAL (Microcontroller Abstraction Layer)

The MCAL layer provides low-level hardware abstraction for microcontroller peripherals:

- **GPIO Driver**: Pin configuration and control for all digital I/O operations
- **ADC Driver**: Analog-to-digital conversion for sensor readings
- **PWM Driver**: Pulse width modulation using Timer0 for motor speed control

### HAL (Hardware Abstraction Layer)

The HAL layer provides high-level interfaces for external hardware components:

- **LCD Driver**: 16x2 display management in 8-bit mode
- **LM35 Sensor Driver**: Temperature measurement and conversion
- **LDR Sensor Driver**: Light intensity measurement and percentage calculation
- **Flame Sensor Driver**: Fire detection using digital input
- **DC Motor Driver**: Fan control with direction and speed management
- **LED Driver**: Multi-color LED control for lighting indication
- **Buzzer Driver**: Alert system for critical warnings

### Application Layer

The application layer implements the main system logic:

- **Main Control Logic**: Coordinates all system operations
- **Environmental Monitoring**: Continuous sensor data acquisition
- **Decision Making**: Automated control based on sensor readings
- **Safety Management**: Fire detection and emergency response
- **Display Management**: Real-time status updates on LCD

---

## Project Structure

```
smart_home_automation/
├── MCAL/
│   ├── adc.c                   # ADC driver implementation
│   ├── adc.h                   # ADC driver header
│   ├── gpio.c                  # GPIO driver implementation
│   ├── gpio.h                  # GPIO driver header
│   ├── pwm.c                   # PWM driver implementation
│   └── pwm.h                   # PWM driver header
│
├── HAL/
│   ├── buzzer.c                # Buzzer driver implementation
│   ├── buzzer.h                # Buzzer driver header
│   ├── DC_motor.c              # DC motor driver implementation
│   ├── DC_motor.h              # DC motor driver header
│   ├── flame_sensor.c          # Flame sensor driver implementation
│   ├── flame_sensor.h          # Flame sensor driver header
│   ├── lcd.c                   # LCD driver implementation
│   ├── lcd.h                   # LCD driver header
│   ├── ldr_sensor.c            # LDR sensor driver implementation
│   ├── ldr_sensor.h            # LDR sensor driver header
│   ├── led.c                   # LED driver implementation
│   ├── led.h                   # LED driver header
│   ├── lm35_sensor.c           # LM35 temperature sensor driver
│   └── lm35_sensor.h           # LM35 temperature sensor header
│
├── Application/
│   └── smart_home_automation.c # Main application file
│
├── Common/
│   ├── common_macros.h         # Common utility macros
│   └── std_types.h             # Standard data types
│
├── .settings/                  # IDE configuration files
├── Debug/                      # Build output directory
├── .cproject                   # Eclipse project configuration
└── .project                    # Eclipse project file
```

---

## Getting Started

**Prerequisites:**

1. Install Proteus 8 Professional or later
2. Install AVR toolchain (AVR GCC compiler)
3. Download the Flame Sensor Proteus Library from the provided link
4. Install the library in Proteus

**Simulation Setup:**

1. Clone or download this repository to your local machine
2. Open the Proteus schematic file
3. Ensure all component libraries are properly loaded
4. Load the compiled HEX file into the ATmega32 microcontroller in Proteus
5. Run the simulation

**Building the Project:**

1. Open the project in your preferred IDE (Eclipse, Atmel Studio, etc.)
2. Configure the build settings for ATmega32 with 16 MHz frequency
3. Build the project to generate the HEX file
4. Use the HEX file in Proteus simulation or flash it to physical hardware

**Hardware Implementation:**

1. Assemble the circuit according to the provided schematic
2. Connect the ATmega32 to the programmer
3. Flash the HEX file using avrdude or your preferred programming tool
4. Power up the system and test all functionalities

---

## Pin Configuration

**ADC Channels:**
- PA0: LDR Sensor (ADC Channel 0)
- PA1: LM35 Temperature Sensor (ADC Channel 1)

**LCD Connections:**
- PD0: RS (Register Select)
- PD1: Enable
- PORTC: Data pins (8-bit mode)
- R/W: Connected to Ground (write mode only)

**Motor Control (H-Bridge):**
- PB0: IN1
- PB1: IN2
- PB3: Enable1 (OC0 - PWM output)

**Indicators:**
- PB5: Red LED
- PB6: Green LED
- PB7: Blue LED

**Safety:**
- PD2: Flame Sensor Input
- PD3: Buzzer Output

---

## Driver Specifications

**ADC Driver:**
- Reference Voltage: Internal 2.56V
- Prescaler: F_CPU/128
- Resolution: 10-bit

**PWM Driver:**
- Timer: Timer0
- Mode: Non-inverting PWM
- Prescaler: F_CPU/1024
- Duty Cycle Range: 0-100%

**Temperature Sensor:**
- Sensor: LM35
- Resolution: 10mV per degree Celsius
- Range: 0°C to 150°C

**LDR Sensor:**
- Maximum Voltage: 2.56V
- Light Intensity Range: 0-100%

---

## Screenshots

### Circuit Schematic

The complete circuit design showing all connections between the ATmega32 microcontroller and peripheral devices.

![Circuit Schematic](Screenshots/schematic.png)

### LCD Display

Real-time system status showing fan state and environmental readings.

![LCD Display](Screenshots/lcd.png)

### Additional Resources

**Flame Sensor Library:**
[Download Flame Sensor Proteus Library](https://www.mediafire.com/file/cnrdckfrdxun270/Flame-Sensor-Library-For-Proteus-main.zip/file)
---

---
## Connect With Me

### Professional Profiles

[![LinkedIn](https://img.shields.io/badge/LinkedIn-0077B5?style=for-the-badge&logo=linkedin&logoColor=white)](https://www.linkedin.com/in/asser-hossam)

[![GitHub](https://img.shields.io/badge/GitHub-100000?style=for-the-badge&logo=github&logoColor=white)](https://github.com/asserhossam74)

[![Email](https://img.shields.io/badge/Email-D14836?style=for-the-badge&logo=gmail&logoColor=white)](mailto:asserelhosary@gmail.com)

### Contact Information

For questions, collaborations, or technical discussions:

- **LinkedIn:** https://www.linkedin.com/in/asser-hossam  
- **Email:** asserelhosary@gmail.com  
- **GitHub:** https://github.com/asserhossam74

---
---

### Acknowledgments

This project was developed as part of the Standard Embedded Systems Diploma at **Edges For Training**.

Special thanks to **Eng. Mohamed Tarek** for invaluable guidance and mentorship throughout this project.

### Project Highlights

- Layered architecture design for embedded systems
- Real-time sensor data acquisition and processing
- PWM-based motor speed control
- Multi-sensor integration and coordination
- Safety-critical system design with fire detection
- Professional embedded C coding practices
- Hardware abstraction for portable code
