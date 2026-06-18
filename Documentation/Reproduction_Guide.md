# Reproduction Guide

## Overview

This document describes how to recreate the Smart Bicycle Lock hardware and firmware platform.

---

## Required Hardware

### Core Controller

* STM32F303RE Development Board

### Sensors

* ADXL335 Accelerometer
* NEO-6M GPS Module

### Communication

* HC-05 Bluetooth Module

### Actuation

* SG90 Servo Motor
* Active Buzzer
* LED Indicator

### Power

* 3.3V Logic Supply
* 5V Supply for Servo and Peripherals

---

## Software Requirements

### Development Environment

* STM32CubeIDE
* STM32CubeMX

### Firmware

Included in:

```text
Firmware/
```

---

## Hardware Connections

Refer to:

```text
Documentation/Hardware.md
```

for complete wiring information.

---

## Build Steps

### 1. Open STM32CubeIDE

Import the project from:

```text
Firmware/
```

### 2. Load IOC Configuration

Open:

```text
SCL_3.ioc
```

and verify peripheral assignments.

### 3. Build Project

Select:

```text
Project → Build Project
```

### 4. Flash Firmware

Connect the STM32 board through ST-Link.

Flash the generated firmware image.

### 5. Verify Operation

Expected behavior:

* Bluetooth module powers on.
* GPS module begins acquiring satellites.
* Servo responds to lock/unlock commands.
* Motion events trigger theft detection.
* Alarm activates when threshold is exceeded.

---

## Bluetooth Commands

| Command | Function       |
| ------- | -------------- |
| L       | Lock Bicycle   |
| U       | Unlock Bicycle |

---

## Expected Workflow

1. Power system.
2. Pair smartphone with HC-05.
3. Send 'L' command.
4. Servo enters lock position.
5. System enters monitoring mode.
6. Generate motion/vibration.
7. Theft mode activates.
8. GPS coordinates stream through Bluetooth.
9. Send 'U' command.
10. Alarm clears and system unlocks.

---

## Future Improvements

* RFID Authentication
* Mobile Application
* GSM Notifications
* Cloud Connectivity
* Power Optimization
* Advanced Motion Classification
