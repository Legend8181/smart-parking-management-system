# Wiring guide — dual-sensor version

## Components
- Arduino UNO
- 2 × HC-SR04 ultrasonic sensors (one at entry, one at exit)
- Servo motor for the barrier
- 16x2 LCD with I2C backpack
- Jumper wires and suitable regulated power supply

## Connections

| Component | Arduino UNO |
|---|---|
| Entry HC-SR04 VCC / GND | 5V / GND |
| Entry TRIG / ECHO | D9 / D10 |
| Exit HC-SR04 VCC / GND | 5V / GND |
| Exit TRIG / ECHO | D11 / D12 |
| Servo signal | D6 |
| LCD SDA / SCL | A4 / A5 |
| LCD VCC / GND | 5V / GND |

Power the servo from an appropriately rated external 5V supply if needed. Connect external supply ground to Arduino GND. Do not overload the Arduino 5V pin.

## Sensor placement and direction logic
Install the two sensors in sequence along a single, narrow vehicle lane:
- Entry sensor first, then exit sensor: detected as an arrival.
- Exit sensor first, then entry sensor: detected as a departure.

Aim each sensor across the vehicle path at a height and angle that detects a vehicle body. Keep them far enough apart to avoid simultaneous triggering, but close enough that a vehicle passes the second sensor within the configured 1.8-second sequence window. Adjust placement and DETECTION_CM during testing.

The sketch requires both sensors to clear before another crossing. This remains a prototype: tailgating, reversing, pedestrians, unusual vehicle shapes and simultaneous triggers can cause errors. A commercial installation needs a controlled lane, additional validation and fail-safe barrier hardware.

## Upload and test
1. Install the LiquidCrystal_I2C library in Arduino IDE.
2. Select Arduino UNO and the correct serial port.
3. Upload arduino/parking_system.ino.
4. Open Serial Monitor at 9600 baud. Each JSON line reports vehicle count, available spaces, both sensor distances, barrier state and latest event.
5. For physical dashboard monitoring, run Flask on the same computer connected to Arduino, with SIMULATION_MODE=false and SERIAL_PORT set to the board's port.

## Cloud limitation
Render cannot read a USB serial port attached to your personal computer. Keep the hosted dashboard in simulation mode, or build a separate authenticated network gateway for cloud telemetry.
