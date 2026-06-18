# Demo Evidence

## Demonstrated Features

The following functionality was successfully demonstrated during the final project presentation:

### Bluetooth Lock Control

* Smartphone connected to HC-05 Bluetooth module.
* Lock command ('L') transmitted successfully.
* Servo moved to lock position.
* System entered monitoring mode.

### Bluetooth Unlock Control

* Unlock command ('U') transmitted successfully.
* Servo moved to unlock position.
* Alarm and theft monitoring were disabled.

### Motion-Based Theft Detection

* Motion sensor monitored vibration while in locked state.
* Theft detection logic triggered when movement threshold was exceeded.

### Alarm Activation

* Active buzzer activated during theft events.
* Alarm LED illuminated to indicate unauthorized movement.

### GPS Tracking

* NEO-6M GPS data received by STM32.
* GPS coordinates streamed through Bluetooth during theft mode.
* GPS streaming stopped automatically after unlock operation.

## Prototype Demonstration

The complete hardware prototype was assembled and demonstrated using:

* STM32F303RE Development Board
* HC-05 Bluetooth Module
* NEO-6M GPS Module
* ADXL335 Accelerometer
* SG90 Servo Motor
* Active Buzzer
* LED Indicators

Demonstration videos are available in the project records and were presented during the final project evaluation.
