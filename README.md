# Smart Parking Management System

An Arduino + Python Flask prototype with a responsive live parking dashboard.

## Features
- Live dashboard with occupancy, available spaces, barrier state and activity.
- Simulation mode for cloud hosting (no Arduino/USB connection required).
- Hardware mode for a locally connected Arduino over USB serial.
- Arduino sketch for ultrasonic vehicle detection, servo barrier and I2C LCD.
- Health and status endpoints.

## Important prototype limitation
The supplied hardware design uses one ultrasonic sensor at the entrance. It can count detected arrivals, but cannot reliably determine whether a vehicle is entering or leaving. Therefore its occupancy is an entry counter, not verified live occupancy. For accurate two-way tracking, install separate entry and exit sensors and implement direction sequencing before relying on availability figures.

## Run locally
```bash
python -m venv .venv
# Windows: .venv\\Scripts\\activate
# Linux/macOS: source .venv/bin/activate
pip install -r requirements.txt
python app.py
```
Open http://127.0.0.1:5000. Simulation mode is enabled by default.

## Hardware mode
Set `SIMULATION_MODE=false` and `SERIAL_PORT` to the Arduino port (for example COM3 on Windows or /dev/ttyACM0 on Linux), then run locally. The cloud host cannot access a USB-connected Arduino attached to your personal computer.

## Deploy on Render
1. Push this repository to GitHub.
2. In Render, choose **New → Blueprint** and select this repository.
3. Render reads `render.yaml`; keep `SIMULATION_MODE=true` for the hosted dashboard.
4. Open the service URL Render assigns.

## API
- `GET /` dashboard
- `GET /status` current parking status JSON
- `GET /health` health check

## Hardware
Arduino UNO, HC-SR04 ultrasonic sensor, servo motor, 16x2 I2C LCD. See [wiring guide](docs/wiring-guide.md).
