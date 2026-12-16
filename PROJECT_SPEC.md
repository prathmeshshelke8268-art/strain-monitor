# Strain Monitor — Project Specification

## 1. Project purpose

Build an IoT-based strain-gauge monitoring system. An ESP8266 NodeMCU should acquire a verified strain signal, serve a laptop-friendly web dashboard over Wi-Fi, display live microstrain (με), plot a real-time graph, and let the user export recorded readings as CSV.

The desired dashboard should visually follow the user-provided reference image:
- dark navy / blue background
- neon green and cyan highlights
- large circular strain gauge
- range shown as -2000 to +2000 με
- ZERO / TARE and REFRESH controls
- ADC count and input-voltage tiles
- controller and ADC online/offline status
- real-time strain graph
- system information including Wi-Fi, I²C address, refresh rate, and last update

## 2. User's known hardware (confirmed from conversation)

- ESP8266 NodeMCU development board
- ADS1115 I²C ADC module
- L05-05 strain meter / signal-conditioning display module
- Load cell / strain gauge is currently connected to the L05-05 meter (user-reported)
- Laptop is the dashboard client
- The user has shared a photo of the L05-05 label. Visible label information:
  - Model: L05-05
  - Input type: Differential
  - Input: 2V DC (as printed; verify exact interpretation from manufacturer documentation)
  - Supply: +5V DC
  - The label shows input terminals IN+, IN−, GND, and +5V.

## 3. Critical unknowns — do not guess

The L05-05 label and photos available so far do NOT establish a separate analog output, serial output, or digital communications interface from the L05-05 to the ESP8266/ADS1115.

IN+ and IN− are labelled as differential INPUT terminals. Do not treat them as output terminals. Do not connect them to ADS1115 A0/A1 as a signal source unless authoritative documentation or measurements establish that they are outputs (the label currently suggests the opposite).

Before implementing live acquisition, inspect the physical board and obtain:
1. Clear photos of every terminal/connector on the L05-05, including PCB silkscreen.
2. Manufacturer datasheet or circuit documentation, if available.
3. Exact load-cell wire count and wire-colour mapping.
4. A multimeter measurement of candidate output pins relative to signal ground, with the module powered safely.
5. Confirmation whether the L05-05 has an analog output, UART, RS-232/RS-485, or another output interface.

If L05-05 has no usable output, propose a suitable load-cell amplifier/ADC path (for example, an HX711 module) as an alternative, but do not silently redesign the user's hardware. Explain the required hardware change and ask for confirmation.

## 4. Safety and electrical constraints

- Never connect 5V directly to ESP8266 GPIO pins or ADS1115 analog inputs.
- ADS1115 VDD should normally be 3.3V when interfacing its I²C pins directly with ESP8266 3.3V logic.
- NodeMCU I²C wiring commonly uses D2/GPIO4 for SDA and D1/GPIO5 for SCL; verify the selected board pinout.
- Common ground is required only where the signal interface is designed to be ground-referenced and electrically compatible. Do not assume isolation or ground compatibility.
- L05-05 +5V is its supply input, not an ADS1115 input. Use a regulated 5V supply with correct polarity and adequate current, after confirming terminal markings.
- Do not power or rewire the circuit while connections are being changed. Disconnect power first.
- Do not connect a differential signal to ADS1115 single-ended inputs without checking common-mode voltage, polarity, input range, and grounding. If a differential measurement is appropriate, use ADS1115 differential channel configuration and verify all voltage limits.
- Never claim hardware is safe or correctly wired based only on an unclear photograph.

## 5. Intended system architecture

Target architecture after hardware interface is verified:

Load cell -> verified signal-conditioning / amplifier stage -> ADC (ADS1115 or the confirmed module) -> ESP8266 NodeMCU -> Wi-Fi HTTP server -> laptop browser dashboard.

The exact sensor-acquisition path is a blocking design decision until Section 3 is resolved.

## 6. Dashboard functional requirements

### Live measurement
- Display signed strain value in microstrain (με), to three decimal places.
- Display a gauge covering -2000 to +2000 με.
- Clamp the gauge visual position to the display range, but preserve/report the actual numeric value and indicate over-range.
- Do not label raw voltage or ADC counts as calibrated microstrain.
- Include an explicit calibration process and calibration constants.

### Live graph
- Plot incoming strain samples over time.
- Clearly show an empty/waiting state when no valid sensor data is available.
- Show connection loss and stale-data state.
- Keep a bounded rolling window in browser memory.

### Controls
- ZERO / TARE: send a real command to the controller and update the displayed offset only after acknowledgement.
- REFRESH: request a fresh reading.
- Disable or visibly reject controls when the controller is offline.
- Do not simulate a successful tare or live reading.

### Data saving
- Save timestamped readings to CSV.
- Include at least timestamp, raw ADC counts (when available), voltage (when available), calibrated strain (when valid), and status.
- Make it clear whether CSV contains only the currently retained browser samples or a longer server-side log.
- If persistent logging is required, implement it deliberately (e.g. browser download, ESP flash with wear considerations, or laptop-side logging service); do not imply browser memory is permanent.

### Status and diagnostics
- Show ESP8266 online/offline, ADC online/offline, Wi-Fi status, I²C address, refresh interval, last successful update, and error messages.
- Distinguish controller connectivity from sensor/ADC validity.

## 7. Proposed HTTP API contract

Use this contract unless the implementation documents and updates it consistently in both firmware and frontend.

### GET /api/status
Example response:
```json
{
  "controller": "online",
  "wifi": true,
  "ip": "192.168.1.50",
  "adc": {"present": true, "type": "ADS1115", "i2cAddress": "0x48"},
  "sensor": {"valid": false, "message": "Signal path not configured"}
}
```

### GET /api/data
Example response when acquisition is verified:
```json
{
  "timestamp": 1730000000000,
  "valid": true,
  "rawAdc": 1234,
  "voltage": 0.1234,
  "strainMicrostrain": 12.345,
  "unit": "με"
}
```

If no calibrated strain is available, return `valid:false` and a clear reason. Never return fabricated sample values.

### POST /api/tare
- Perform a tare/zero operation only if the sensor path is valid.
- Return an explicit success/failure response.
- Do not reset calibration slope unless specifically requested.

### CORS / hosting
Prefer serving the dashboard HTML directly from the ESP8266 web server so browser requests are same-origin. If HTML is opened as a local file or served from another host, configure CORS intentionally and document the exact setup. Do not hardcode an unverified IP address.

## 8. Software implementation requirements

### Firmware
- Arduino IDE / ESP8266 core.
- Use stable, maintained libraries and document exact installation names.
- Use non-blocking timing (`millis`) for periodic sampling and server handling.
- Keep Wi-Fi credentials in a separate, untracked secrets header or provide a setup page; never commit real passwords.
- Provide clear serial diagnostics.
- Check I²C device presence and ADS1115 initialization before reporting it online.
- Separate raw acquisition, voltage conversion, calibration, tare offset, and HTTP serialization.
- Include robust handling for Wi-Fi disconnects, missing ADC, invalid sensor readings, and JSON errors.
- Do not hardcode a calibration factor without measured calibration data.

### Frontend
- Responsive single-page HTML/CSS/JavaScript dashboard.
- Match the supplied visual reference as closely as practical.
- Use safe DOM updates and handle network errors/timeouts.
- Poll at a documented rate; do not overload ESP8266.
- Use a graph implementation that works offline or explain any external dependency.
- CSV export must quote/escape values correctly.

## 9. Calibration requirements

Provide a guided calibration workflow:
1. Confirm sensor mechanics and wiring.
2. Record unloaded/zero baseline.
3. Apply a known reference load or known strain.
4. Record raw ADC values and the known reference.
5. Calculate and store calibration slope and offset.
6. Verify at a second known point.
7. Display calibration state and units.

Do not invent calibration constants or claim accuracy without test data. Strain conversion depends on the actual sensor, bridge arrangement, excitation, amplifier gain, and mechanical setup.

## 10. Suggested project structure

```text
strain-monitor/
├── AGENTS.md                 # Always-on Antigravity workspace instructions
├── PROJECT_SPEC.md           # This complete project specification
├── README.md                 # Setup and usage guide
├── firmware/
│   ├── strain_monitor.ino
│   └── secrets.example.h
├── web/
│   └── index.html
├── docs/
│   ├── hardware-wiring.md
│   ├── calibration.md
│   └── test-plan.md
└── data/
    └── .gitkeep
```

## 11. Definition of done

- Hardware signal path is documented and electrically verified.
- Firmware reports actual controller, ADC, and sensor states separately.
- Dashboard loads on the laptop through the documented network address.
- Live value updates only from real valid sensor readings.
- Graph updates from real readings and shows stale/offline states.
- Tare sends a real command and reports acknowledgement.
- CSV exports timestamped real readings with clear field names.
- Calibration is based on measured reference data.
- README explains wiring, libraries, firmware upload, Wi-Fi setup, dashboard access, calibration, and troubleshooting.
- No fake readings, fake online indicators, or unverified hardware assumptions remain.

## 12. First task for Antigravity

Do not immediately generate final firmware or pretend the current wiring is confirmed.

First:
1. Read this specification and inspect the existing workspace files.
2. Ask for or inspect the missing L05-05 output-interface information.
3. Produce a hardware interface decision note listing confirmed facts, unknowns, and safe next measurements.
4. Propose the smallest viable verified signal path.
5. Only after the user confirms the hardware path, implement firmware and frontend together against one consistent API contract.
6. Test the API with clearly labelled mock data only in a separate development mode. Mock data must never be presented as live sensor data.
