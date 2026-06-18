# Firmware State Machine

The Smart Bicycle Lock firmware is implemented as an event-driven finite state machine (FSM). The system transitions between operational states based on Bluetooth commands and motion sensor events.

```mermaid
stateDiagram-v2

    [*] --> UNLOCKED

    UNLOCKED --> LOCKING : Bluetooth Command 'L'

    LOCKING --> GRACE_PERIOD : Servo Locked

    GRACE_PERIOD --> LOCKED : 2s Delay Complete

    LOCKED --> THEFT_MODE : Motion Threshold Exceeded

    THEFT_MODE --> ALARM_ACTIVE : Theft Detected

    ALARM_ACTIVE --> GPS_TRACKING : GPS Data Available

    GPS_TRACKING --> ALARM_ACTIVE : Continue Monitoring

    ALARM_ACTIVE --> UNLOCKED : Bluetooth Command 'U'

    LOCKED --> UNLOCKED : Bluetooth Command 'U'
```

## State Descriptions

### UNLOCKED

* Servo positioned at unlock angle.
* Alarm disabled.
* Waiting for user lock command.

### LOCKING

* Servo moves to lock position.
* Initial lock sequence starts.

### GRACE_PERIOD

* 2-second delay after locking.
* Prevents false theft alarms caused by servo movement or user handling.

### LOCKED

* Accelerometer continuously monitored.
* Baseline ADC value used for vibration comparison.

### THEFT_MODE

* Triggered when vibration exceeds threshold for multiple consecutive samples.
* Theft flag enabled.

### ALARM_ACTIVE

* Buzzer activated.
* Alarm LED enabled.
* User alerted through Bluetooth.

### GPS_TRACKING

* NEO-6M GPS data forwarded to smartphone.
* Only GPGGA location messages are transmitted.

```
```
