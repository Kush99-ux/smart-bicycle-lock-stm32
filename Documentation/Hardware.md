# Hardware Configuration

## Microcontroller

* STM32F303RE Development Board
* ARM Cortex-M4 Core
* STM32CubeIDE Development Environment

---

## Hardware Components

| Component              | Purpose                        |
| ---------------------- | ------------------------------ |
| STM32F303RE            | Main controller                |
| ADXL335 Accelerometer  | Motion and theft detection     |
| HC-05 Bluetooth Module | Wireless lock/unlock control   |
| NEO-6M GPS Module      | Location tracking during theft |
| SG90 Servo Motor       | Physical locking mechanism     |
| Active Buzzer          | Audible alarm                  |
| LED Indicator          | Visual alarm                   |

---

## STM32 Pin Mapping

### HC-05 Bluetooth

| HC-05 Pin | STM32 Pin       |
| --------- | --------------- |
| TX        | PB7 (USART1_RX) |
| RX        | PB6 (USART1_TX) |
| VCC       | 5V              |
| GND       | GND             |

---

### NEO-6M GPS

| GPS Pin | STM32 Pin       |
| ------- | --------------- |
| TX      | PC11 (UART4_RX) |
| RX      | PC10 (UART4_TX) |
| VCC     | 5V              |
| GND     | GND             |

---

### SG90 Servo Motor

| Servo Pin | STM32 Pin      |
| --------- | -------------- |
| Signal    | PA0 (TIM2_CH1) |
| VCC       | External 5V    |
| GND       | GND            |

---

### ADXL335 Accelerometer

| ADXL335 Pin | STM32 Pin      |
| ----------- | -------------- |
| X-OUT       | PA1 (ADC1_IN2) |
| VCC         | 3.3V           |
| GND         | GND            |

---

### Alarm Components

| Device        | STM32 Pin |
| ------------- | --------- |
| Active Buzzer | PB0       |
| Alarm LED     | PA10      |
| Status LED    | PA5       |

---

## Peripheral Usage

| Peripheral     | Usage                   |
| -------------- | ----------------------- |
| ADC1           | Accelerometer sampling  |
| TIM2 Channel 1 | Servo PWM generation    |
| USART1         | Bluetooth communication |
| UART4          | GPS communication       |
| GPIO           | Alarm outputs           |

---

## Power Configuration

* STM32 and sensor logic powered from 3.3V
* GPS and Bluetooth modules powered from 5V
* Servo powered from external 5V source
* Common ground shared across all modules
