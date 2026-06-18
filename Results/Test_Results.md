# Test Results

## Test 1: Bluetooth Lock/Unlock

### Objective

Verify wireless lock and unlock functionality through HC-05 Bluetooth communication.

### Procedure

1. Pair smartphone with HC-05 module.
2. Send command 'L'.
3. Observe servo movement.
4. Send command 'U'.
5. Observe servo return to unlock position.

### Result

PASS

### Observation

Servo successfully responded to lock and unlock commands received through Bluetooth.

---

## Test 2: Motion Detection

### Objective

Verify theft detection using ADXL335 accelerometer.

### Procedure

1. Lock the system.
2. Wait for grace period to expire.
3. Introduce vibration and movement.
4. Monitor system response.

### Result

PASS

### Observation

System detected abnormal vibration and entered theft mode.

---

## Test 3: Alarm Activation

### Objective

Verify alarm subsystem operation.

### Procedure

1. Trigger theft detection.
2. Observe buzzer and LED.

### Result

PASS

### Observation

Buzzer and LED activated immediately after theft detection.

---

## Test 4: GPS Tracking

### Objective

Verify GPS location forwarding during theft mode.

### Procedure

1. Trigger theft mode.
2. Monitor Bluetooth terminal output.
3. Observe GPS messages.

### Result

PASS

### Observation

GPS coordinates were forwarded only during theft mode.

---

## Test Summary

| Test              | Status |
| ----------------- | ------ |
| Bluetooth Control | PASS   |
| Motion Detection  | PASS   |
| Alarm Activation  | PASS   |
| GPS Tracking      | PASS   |

Overall System Status: PASS
