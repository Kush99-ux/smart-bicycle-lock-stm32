# Smart Bicycle Lock using STM32F303RE

An embedded IoT-based bicycle security system built on the STM32F303RE microcontroller. The system combines Bluetooth-based lock control, vibration-based theft detection, GPS location tracking, and servo-actuated locking to provide a low-cost anti-theft solution for bicycles.

![Prototype Overview](Images/Prototype_Overview.png)

---

## Project Overview

The Smart Bicycle Lock is an embedded security system designed to improve bicycle protection through real-time monitoring and theft detection.

The system uses an STM32F303RE microcontroller as the central controller and integrates:

* HC-05 Bluetooth Module for lock/unlock control
* ADXL335 Accelerometer for motion detection
* NEO-6M GPS Module for theft tracking
* SG90 Servo Motor for lock actuation
* Active Buzzer and LED indicators for alarms

When abnormal movement is detected while the bicycle is locked, the system enters theft mode, activates the alarm subsystem, and begins transmitting GPS location data to the user's smartphone.

---

## Key Features

* Bluetooth-Based Lock and Unlock Control
* Servo-Actuated Locking Mechanism
* Motion-Based Theft Detection
* GPS Tracking During Theft Events
* Real-Time Alert Notifications
* Event-Driven Firmware Architecture
* STM32 HAL-Based Peripheral Integration
* UART, ADC, PWM, and GPIO Communication

---

## System Architecture

```mermaid
flowchart LR

    ADXL335["ADXL335 Accelerometer"]
    GPS["NEO-6M GPS"]
    BT["HC-05 Bluetooth"]

    STM["STM32F303RE"]

    SERVO["SG90 Servo"]
    BUZZER["Active Buzzer"]
    LED["Alarm LED"]
    PHONE["User Smartphone"]

    ADXL335 -->|ADC1| STM
    GPS -->|UART4| STM
    BT <--> |USART1| STM

    STM -->|PWM TIM2| SERVO
    STM -->|GPIO| BUZZER
    STM -->|GPIO| LED

    BT --> PHONE
```

For detailed architecture information see:

📄 `Documentation/Architecture.md`

---

## Hardware Components

| Component     | Function                |
| ------------- | ----------------------- |
| STM32F303RE   | Main Controller         |
| HC-05         | Bluetooth Communication |
| ADXL335       | Motion Detection        |
| NEO-6M        | GPS Tracking            |
| SG90 Servo    | Lock Actuation          |
| Active Buzzer | Audible Alarm           |
| LED Indicator | Visual Alarm            |

Complete hardware configuration is available in:

📄 `Documentation/Hardware.md`

---

## Firmware State Machine

```mermaid
stateDiagram-v2

    [*] --> UNLOCKED

    UNLOCKED --> LOCKING : Bluetooth Command 'L'

    LOCKING --> GRACE_PERIOD : Servo Locked

    GRACE_PERIOD --> LOCKED : 2s Delay Complete

    LOCKED --> THEFT_MODE : Motion Threshold Exceeded

    THEFT_MODE --> ALARM_ACTIVE

    ALARM_ACTIVE --> GPS_TRACKING

    GPS_TRACKING --> ALARM_ACTIVE

    ALARM_ACTIVE --> UNLOCKED : Bluetooth Command 'U'

    LOCKED --> UNLOCKED : Bluetooth Command 'U'
```

Detailed state descriptions:

📄 `Documentation/State_Machine.md`

---

## Project Demonstration

### Bluetooth Terminal Output

![Bluetooth Output](Images/Bluetooth_Terminal_Output.png)

### GPS Tracking Output

![GPS Tracking](Images/GPS_Tracking_Output.png)

### Lock / Unlock Demonstration

![Lock Unlock Demo](Images/Lock_Unlock_Demo.png)

### Prototype Setup

![Prototype Setup](Images/Prototype_Demo_Setup.png)

---

## Test Results

| Test                    | Status |
| ----------------------- | ------ |
| Bluetooth Communication | PASS   |
| Lock / Unlock Operation | PASS   |
| Motion Detection        | PASS   |
| Alarm Activation        | PASS   |
| GPS Tracking            | PASS   |

Detailed test documentation:

📄 `Results/Test_Results.md`

Demo evidence:

📄 `Results/Demo_Evidence.md`

---

## Repository Structure

```text
smart-bicycle-lock-stm32/
│
├── README.md
├── LICENSE
├── .gitignore
│
├── Documentation/
│   ├── Architecture.md
│   ├── Firmware_Architecture.md
│   ├── Hardware.md
│   ├── Project_Presentation.pdf
│   ├── Project_Report.pdf
│   ├── Reproduction_Guide.md
│   └── State_Machine.md
│
├── Firmware/
│   ├── Core/
│   ├── Drivers/
│   ├── SCL_3.ioc
│   └── STM32F303RETX_FLASH.ld
│
├── Images/
│
└── Results/
```

---

## Building the Project

### Requirements

* STM32CubeIDE
* STM32CubeMX
* STM32F303RE Development Board

### Build Steps

1. Open STM32CubeIDE.
2. Import the project from the `Firmware` directory.
3. Open `SCL_3.ioc`.
4. Build the project.
5. Flash the firmware using ST-Link.
6. Connect hardware according to `Documentation/Hardware.md`.

Detailed instructions:

📄 `Documentation/Reproduction_Guide.md`

---

## Documentation

| Document                 | Description               |
| ------------------------ | ------------------------- |
| Architecture.md          | System Architecture       |
| Hardware.md              | Hardware Configuration    |
| Firmware_Architecture.md | Firmware Design           |
| State_Machine.md         | System State Machine      |
| Reproduction_Guide.md    | Build Instructions        |
| Project_Report.pdf       | Detailed Technical Report |
| Project_Presentation.pdf | Project Presentation      |

---

## Future Improvements

* RFID Authentication
* Mobile Application Interface
* GSM-Based Notifications
* Cloud Connectivity
* Battery Management System
* Low-Power Optimization
* Advanced Motion Classification

---

## Author

**Kush Sahu**

Electronics and Communication Engineering
Shiv Nadar University

---

## License

This project is released under the MIT License.
