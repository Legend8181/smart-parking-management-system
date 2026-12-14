# Smart Parking Management System

An Arduino + Python Flask prototype with a responsive live parking dashboard.

## Features
- Live dashboard with occupancy, available spaces, barrier state and activity.
- Simulation mode for cloud hosting (no Arduino/USB connection required).
- Hardware mode for a locally connected Arduino over USB serial.
- Two ultrasonic sensors detect crossing direction: entry sensor then exit sensor means arrival; reverse order means departure.
- Servo barrier and I2C LCD support.
- Health and status endpoints, tests and GitHub Actions workflow.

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
Use two HC-SR04 sensors. Set SIMULATION_MODE=false and SERIAL_PORT to the Arduino port (for example COM3 on Windows or /dev/ttyACM0 on Linux), then run locally. The cloud host cannot access a USB-connected Arduino attached to your personal computer.

See docs/wiring-guide.md.

## Direction detection and limitations
The sketch detects entry when the entry sensor triggers before the exit sensor, and departure in the reverse order. This is a prototype. Accurate results depend on controlled single-lane sensor placement and timing. Tailgating, reversing, pedestrians and simultaneous triggers may cause incorrect counts; do not use as a safety-critical or commercial occupancy system without further validation and fail-safe design.

## Deploy on Render
1. Push this repository to GitHub.
2. In Render, choose New → Blueprint and select this repository.
3. Render reads render.yaml; keep SIMULATION_MODE=true for the hosted dashboard.
4. Open the service URL Render assigns.

## API
- GET / dashboard
- GET /status current parking status JSON
- GET /health health check
