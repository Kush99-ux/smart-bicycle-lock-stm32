# System Architecture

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

```
```
