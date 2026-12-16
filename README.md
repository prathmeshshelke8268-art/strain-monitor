# Strain Monitor — Smart Bridge Health & Industrial Load Monitor

## Workspace Overview
- `AGENTS.md` — Persistent workspace rules and safety constraints.
- `PROJECT_SPEC.md` — Complete project specification and HTTP API contract.
- `docs/hardware-interface-decision.md` — Confirmed hardware facts, unresolved L05-05 interface questions, safe verification steps, and viable signal paths.
- `web/index.html` — Smart Bridge Health & Industrial Load Monitor dashboard.
- `dev_server.py` — Lightweight Python development server (mock/simulated API for local UI verification only).
- `firmware/` — Reserved for ESP8266 firmware once hardware interface verification is complete.
- `data/` — Local folder for exported/logged data (`.csv` files are gitignored).

## Quick Start (Local Development Server inside `.venv`)
Activate the virtual environment and start the mock development server:

```powershell
.\.venv\Scripts\Activate.ps1
python dev_server.py
```

Then open `http://127.0.0.1:8000` in your browser.
