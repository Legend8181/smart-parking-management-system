# Wiring guide

## Components
- Arduino UNO
- HC-SR04 ultrasonic sensor
- Servo motor
- 16x2 LCD with I2C backpack
- Jumper wires and suitable regulated power supply

## Connections

| Component | Arduino UNO |
|---|---|
| HC-SR04 VCC | 5V |
| HC-SR04 GND | GND |
| HC-SR04 TRIG | D9 |
| HC-SR04 ECHO | D10 |
| Servo signal | D6 |
| LCD SDA | A4 |
| LCD SCL | A5 |
| LCD VCC/GND | 5V/GND |

Power a servo from an appropriately rated external 5V supply if needed; connect the supply ground to Arduino GND. Do not overload the Arduino 5V pin.

## Upload and test
1. Install the LiquidCrystal_I2C library in Arduino IDE.
2. Select Arduino UNO and the correct serial port.
3. Upload `arduino/parking_system.ino`.
4. Open Serial Monitor at 9600 baud to inspect JSON status messages.
5. Run the Flask app on the same computer with `SIMULATION_MODE=false` and `SERIAL_PORT` set to the board's port.

## Sensor limitation
This sketch uses one entrance sensor. It counts detected arrivals but does not identify departures. A reliable real parking counter needs separate entry and exit sensing (ideally two sensors per lane for direction sequencing), plus logic to reject tailgating and repeated triggers. Do not use this prototype's count as a safety-critical or commercial availability system.
