import os
import sys

# Ensure the repository root is importable in GitHub Actions and local runs.
sys.path.insert(0, os.path.abspath(os.path.join(os.path.dirname(__file__), "..")))

import app as parking_app


def test_health_endpoint():
    client = parking_app.app.test_client()
    response = client.get("/health")
    assert response.status_code == 200
    assert response.get_json()["status"] == "ok"


def test_status_endpoint():
    client = parking_app.app.test_client()
    response = client.get("/status")
    data = response.get_json()
    assert response.status_code == 200
    assert data["total_spaces"] >= 1
    assert data["available"] + data["occupied"] == data["total_spaces"]
    assert isinstance(data["events"], list)


def test_dashboard_loads():
    client = parking_app.app.test_client()
    response = client.get("/")
    assert response.status_code == 200
    assert b"SmartPark" in response.data
