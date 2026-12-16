"""Sync `web/index.html` into `firmware/strain_monitor/web_dashboard.h`.

Reads the single-source frontend dashboard (`web/index.html`) and generates a
PROGMEM C++ raw string literal header so the ESP8266 firmware can serve the
exact same dashboard over `GET /` without requiring LittleFS/SPIFFS uploads.
"""

from __future__ import annotations

from pathlib import Path

ROOT_DIR = Path(__file__).resolve().parent.parent
SRC_HTML = ROOT_DIR / "web" / "index.html"
OUT_HEADER = ROOT_DIR / "firmware" / "strain_monitor" / "web_dashboard.h"
RAW_DELIMITER = "RAW_HTML"


def sync() -> None:
    if not SRC_HTML.is_file():
        raise FileNotFoundError(f"Source dashboard not found: {SRC_HTML}")

    html = SRC_HTML.read_text(encoding="utf-8")
    closing_seq = f"){RAW_DELIMITER}\""
    if closing_seq in html:
        raise ValueError(
            f"Raw string delimiter conflict: '{closing_seq}' found inside {SRC_HTML}"
        )

    OUT_HEADER.parent.mkdir(parents=True, exist_ok=True)
    header_content = (
        "// AUTO-GENERATED FILE — DO NOT EDIT DIRECTLY.\n"
        "// Source: web/index.html\n"
        "// Regenerate with: .venv\\Scripts\\python.exe scripts\\sync_web_header.py\n"
        "\n"
        "#pragma once\n"
        "#include <pgmspace.h>\n"
        "\n"
        f'const char WEB_DASHBOARD_HTML[] PROGMEM = R"{RAW_DELIMITER}(\n'
        f"{html}\n"
        f'){RAW_DELIMITER}";\n'
    )
    OUT_HEADER.write_text(header_content, encoding="utf-8")
    print(f"Synced {SRC_HTML.relative_to(ROOT_DIR)} -> {OUT_HEADER.relative_to(ROOT_DIR)} ({len(html)} bytes)")


if __name__ == "__main__":
    sync()
