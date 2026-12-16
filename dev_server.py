"""Lightweight local development server for the Strain Monitor dashboard.

Serves `web/index.html` and clearly flagged mock endpoints (`/api/status`,
`/api/data`, `/api/tare`) for browser UI verification only.

IMPORTANT: All data returned by this server is SIMULATED mock data and is
explicitly flagged with `"simulated": true`. Never treat it as live hardware.
"""

from __future__ import annotations

import argparse
import json
import math
import threading
import time
from http import HTTPStatus
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import parse_qs, urlparse

ROOT_DIR = Path(__file__).resolve().parent
WEB_DIR = ROOT_DIR / "web"
MOCK_NOTICE = "SIMULATED DEV DATA — NOT LIVE HARDWARE"


class MockSensorState:
    """Thread-safe simulated bridge/load strain generator for UI testing."""

    def __init__(self) -> None:
        self._lock = threading.Lock()
        self._start_time = time.monotonic()
        self._tare_offset = 0.0
        self._last_scenario = "normal"

    def _raw_signal(self, scenario: str) -> float:
        elapsed = time.monotonic() - self._start_time
        if scenario == "heavy":
            return 1120.0 + 180.0 * math.sin(elapsed * 0.8)
        if scenario == "overload":
            return 1720.0 + 140.0 * math.sin(elapsed * 1.1)
        return 240.0 * math.sin(elapsed * 0.65) + 65.0 * math.cos(elapsed * 1.9)

    def read(self, scenario: str = "normal") -> dict:
        with self._lock:
            if scenario in {"normal", "heavy", "overload"}:
                self._last_scenario = scenario
            raw_strain = self._raw_signal(self._last_scenario)
            strain = round(raw_strain - self._tare_offset, 3)
            voltage = round(strain * 0.00018, 4)
            raw_adc = int(round(strain * 11.4))
            return {
                "timestamp": int(time.time() * 1000),
                "valid": True,
                "simulated": True,
                "mockNotice": MOCK_NOTICE,
                "rawAdc": raw_adc,
                "voltage": voltage,
                "strainMicrostrain": strain,
                "unit": "με",
            }

    def tare(self) -> dict:
        with self._lock:
            current_raw = self._raw_signal(self._last_scenario)
            self._tare_offset = current_raw
            return {
                "ok": True,
                "simulated": True,
                "mockNotice": MOCK_NOTICE,
                "message": "Simulated tare offset applied (mock dev server).",
                "tareOffset": round(self._tare_offset, 3),
            }


SENSOR_STATE = MockSensorState()


class StrainDevHandler(BaseHTTPRequestHandler):
    """HTTP handler serving the dashboard and mock API endpoints."""

    server_version = "StrainMonitorDev/1.0"

    def _send_json(self, payload: dict, status: int = HTTPStatus.OK) -> None:
        body = json.dumps(payload).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Cache-Control", "no-store")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def _send_file(self, path: Path, content_type: str) -> None:
        if not path.is_file():
            self.send_error(HTTPStatus.NOT_FOUND, "File not found")
            return
        data = path.read_bytes()
        self.send_response(HTTPStatus.OK)
        self.send_header("Content-Type", content_type)
        self.send_header("Cache-Control", "no-store")
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self) -> None:
        parsed = urlparse(self.path)
        route = parsed.path
        params = parse_qs(parsed.query)

        if route in {"/", "/index.html"}:
            self._send_file(WEB_DIR / "index.html", "text/html; charset=utf-8")
            return

        if route == "/api/status":
            is_demo = params.get("demo", ["0"])[0] == "1"
            self._send_json(
                {
                    "controller": "online",
                    "wifi": True,
                    "ip": self.server.server_address[0],
                    "adc": {"present": True, "type": "ADS1115", "i2cAddress": "0x48"},
                    "sensor": {
                        "valid": is_demo,
                        "message": (
                            MOCK_NOTICE
                            if is_demo
                            else "Mock dev server — enable DEMO MODE in UI for simulated data"
                        ),
                    },
                    "simulated": True,
                    "mockNotice": MOCK_NOTICE,
                    "refreshRate": 500,
                }
            )
            return

        if route == "/api/data":
            scenario = params.get("scenario", ["normal"])[0]
            self._send_json(SENSOR_STATE.read(scenario))
            return

        self.send_error(HTTPStatus.NOT_FOUND, "Unknown endpoint")

    def do_POST(self) -> None:
        parsed = urlparse(self.path)
        if parsed.path == "/api/tare":
            self._send_json(SENSOR_STATE.tare())
            return
        self.send_error(HTTPStatus.NOT_FOUND, "Unknown endpoint")

    def log_message(self, format: str, *args: object) -> None:
        # Keep console output concise during polling
        return


def main() -> None:
    parser = argparse.ArgumentParser(description="Run local Strain Monitor mock dev server.")
    parser.add_argument("--host", default="127.0.0.1", help="Bind host (default: 127.0.0.1)")
    parser.add_argument("--port", type=int, default=8000, help="Bind port (default: 8000)")
    args = parser.parse_args()

    server = ThreadingHTTPServer((args.host, args.port), StrainDevHandler)
    print(f"[MOCK DEV SERVER] Serving web/index.html at http://{args.host}:{args.port}")
    print(f"[NOTICE] {MOCK_NOTICE}")
    print("Press Ctrl+C to stop.")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nShutting down dev server.")
    finally:
        server.server_close()


if __name__ == "__main__":
    main()
