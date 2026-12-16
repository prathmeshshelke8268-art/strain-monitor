# Workspace Instructions — Strain Monitor

You are developing the Strain Monitor project. Follow `PROJECT_SPEC.md` as the source of project requirements.

## Non-negotiable rules
- Do not invent hardware pinouts, L05-05 output terminals, load-cell wire colours, calibration constants, voltage readings, or sensor data.
- The L05-05 label identifies IN+ and IN− as differential inputs. Do not connect them to ADS1115 as outputs unless reliable documentation or measurements prove that interpretation.
- Treat the sensor acquisition path as unverified until the L05-05 output interface is identified.
- Never connect 5V to ESP8266 GPIO or ADS1115 analog inputs.
- Use 3.3V logic for direct ESP8266/ADS1115 I²C interfacing and verify board/module details.
- Clearly distinguish mock/demo data from live hardware data. Never show mock data as live.
- Keep firmware and frontend API routes and JSON field names synchronized.
- Never claim a feature works until implemented and tested.
- Do not expose Wi-Fi passwords or other secrets in source control.

## Working method
1. Inspect the repository before editing.
2. Read `PROJECT_SPEC.md`.
3. List confirmed facts, unknowns, and assumptions.
4. Resolve hardware blockers before writing acquisition code.
5. Implement in small stages and explain files changed.
6. Add setup, wiring, calibration, and troubleshooting documentation.
7. Test build/API/UI where possible and report exact results and limitations.

## Product requirements
Build the laptop dashboard to match the user's reference: dark navy panels, neon green/cyan accents, large microstrain gauge (-2000 to +2000 με), Zero/Tare, Refresh, ADC counts, input voltage, controller/ADC status, real-time graph, system information, and CSV export.

The user expects live strain in microstrain (με), not merely raw ADC counts. Only display calibrated microstrain after a valid sensor signal path and calibration have been established.
