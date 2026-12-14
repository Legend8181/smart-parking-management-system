import json
import os
import random
import threading
import time
from collections import deque
from datetime import datetime

from flask import Flask, jsonify, render_template
from werkzeug.utils import secure_filename

app = Flask(__name__)
SIMULATION_MODE = os.getenv("SIMULATION_MODE", "true").lower() == "true"
MAX_SPACES = max(1, int(os.getenv("MAX_SPACES", "10")))
BAUD_RATE = int(os.getenv("BAUD_RATE", "9600"))

lock = threading.Lock()
state = {
    "total_spaces": MAX_SPACES,
    "occupied": 0,
    "available": MAX_SPACES,
    "barrier": "CLOSED",
    "sensor_distance": None,
    "entry_distance": None,
    "exit_distance": None,
    "last_event": "—",
    "connection": "SIMULATION" if SIMULATION_MODE else "CONNECTING",
    "last_updated": None,
}
events = deque(maxlen=30)


def add_event(message, kind="info"):
    events.appendleft({
        "message": message,
        "kind": kind,
        "time": datetime.now().strftime("%H:%M:%S"),
    })


def apply_hardware_message(payload):
    """Accept JSON lines from the Arduino serial stream."""
    with lock:
        if "available" in payload:
            state["available"] = max(0, min(MAX_SPACES, int(payload["available"])))
            state["occupied"] = MAX_SPACES - state["available"]
        if "vehicles" in payload:
            state["vehicles"] = max(0, int(payload["vehicles"]))
        if "distance" in payload:
            state["sensor_distance"] = float(payload["distance"])
        if "entry_distance" in payload:
            state["entry_distance"] = float(payload["entry_distance"])
        if "exit_distance" in payload:
            state["exit_distance"] = float(payload["exit_distance"])
        if payload.get("event") not in (None, "", "NONE"):
            event = str(payload["event"])
            state["last_event"] = event
            labels = {
                "ENTRY": ("Vehicle entered", "success"),
                "EXIT": ("Vehicle exited", "info"),
                "FULL": ("Entry blocked: parking full", "warning"),
                "UNEXPECTED_EXIT": ("Exit detected while counter was zero", "warning"),
            }
            if event in labels:
                add_event(*labels[event])
        if "barrier" in payload:
            state["barrier"] = "OPEN" if str(payload["barrier"]).upper() == "OPEN" else "CLOSED"
        state["connection"] = "ONLINE"
        state["last_updated"] = datetime.now().isoformat(timespec="seconds")


def serial_worker():
    try:
        import serial
        port = os.getenv("SERIAL_PORT", "COM3")
        with serial.Serial(port, BAUD_RATE, timeout=1) as connection:
            with lock:
                state["connection"] = "ONLINE"
            add_event("Arduino serial connection established", "success")
            while True:
                line = connection.readline().decode("utf-8", errors="ignore").strip()
                if not line:
                    continue
                try:
                    payload = json.loads(line)
                    apply_hardware_message(payload)
                except (json.JSONDecodeError, TypeError, ValueError):
                    continue
    except Exception as exc:
        with lock:
            state["connection"] = "OFFLINE"
        add_event("Arduino unavailable: " + str(exc), "warning")


def simulation_worker():
    """Small deterministic-ish demo simulator for hosted dashboards."""
    while True:
        time.sleep(8)
        with lock:
            # Occasionally simulate a car arriving or leaving.
            if random.random() < 0.65:
                if random.random() < 0.58 and state["available"] > 0:
                    state["available"] -= 1
                    add_event("Vehicle arrival simulated", "success")
                    state["barrier"] = "OPEN"
                elif state["occupied"] > 0:
                    state["available"] += 1
                    add_event("Vehicle departure simulated", "info")
                    state["barrier"] = "OPEN"
                else:
                    state["barrier"] = "CLOSED"
            else:
                state["barrier"] = "CLOSED"
            state["occupied"] = MAX_SPACES - state["available"]
            state["last_updated"] = datetime.now().isoformat(timespec="seconds")


add_event("Parking system initialized", "info")
if SIMULATION_MODE:
    threading.Thread(target=simulation_worker, daemon=True).start()
else:
    threading.Thread(target=serial_worker, daemon=True).start()


@app.get("/")
def dashboard():
    return render_template("index.html")


@app.get("/status")
def status():
    with lock:
        snapshot = dict(state)
        snapshot["events"] = list(events)
    snapshot["mode"] = "SIMULATION" if SIMULATION_MODE else "HARDWARE"
    snapshot["occupancy_percent"] = round(
        snapshot["occupied"] / snapshot["total_spaces"] * 100
    )
    return jsonify(snapshot)


@app.get("/health")
def health():
    return jsonify({"status": "ok", "mode": "SIMULATION" if SIMULATION_MODE else "HARDWARE"})


if __name__ == "__main__":
    app.run(host="0.0.0.0", port=int(os.getenv("PORT", "5000")), debug=False)
