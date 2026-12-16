# Hardware Interface Decision Note

**Status:** BLOCKED ON HARDWARE VERIFICATION — Live sensor-acquisition firmware must NOT be written until the L05-05 output interface is verified or an alternative signal path is confirmed.

---

## 1. Confirmed Hardware Facts

Based on `PROJECT_SPEC.md` and the user-provided L05-05 label information:

- **Controller:** ESP8266 NodeMCU development board (3.3V logic).
- **ADC Module:** ADS1115 16-bit I²C ADC module (expected default I²C address `0x48`).
- **Existing Meter / Conditioning Unit:** L05-05 strain meter / signal-conditioning display module:
  - Model: `L05-05`
  - Input type: Differential
  - Printed Input spec: `2V DC` (exact interpretation unverified without manufacturer documentation)
  - Supply: `+5V DC`
  - Visible label terminals: `IN+`, `IN−`, `GND`, and `+5V`
- **Sensor Connection:** Load cell / strain gauge is currently connected to the L05-05 meter (user-reported).
- **Dashboard Client:** Laptop browser connecting over Wi-Fi HTTP.

---

## 2. Unresolved L05-05 Output & Interface Questions (Do Not Guess)

The visible L05-05 label establishes **inputs** and **power** only. It does **not** establish any output interface to feed the ADS1115 or ESP8266.

1. **`IN+` and `IN−` are differential INPUTS, not outputs:** Do not connect `IN+`/`IN−` to ADS1115 `A0`/`A1` as a signal source unless authoritative documentation or electrical measurements prove they carry an output signal.
2. **Missing Output Interface Confirmation:** Does the L05-05 expose an analog voltage/current output, UART, RS-232, RS-485, or any auxiliary connector on the rear or internal PCB?
3. **Missing Physical Documentation:** Clear photographs of **every** side, terminal block, connector, and PCB silkscreen of the L05-05 are needed, along with any manufacturer datasheet or wiring manual.
4. **Load-Cell Wiring Unknowns:** Exact load-cell wire count (4-wire vs. 6-wire) and wire-colour mapping (`Excitation+`, `Excitation−`, `Signal+`, `Signal−`, shield) are not yet documented.
5. **Reference & Grounding Unknowns:** Common-mode voltage, ground reference, and isolation between L05-05 supply `GND` and any potential signal output are unverified.
6. **Meaning of `Input: 2V DC`:** Confirm from manufacturer documentation whether this indicates full-scale input range, excitation voltage, or another rating.

---

## 3. Safe Verification Steps (Before Any ESP8266 / ADS1115 Wiring)

Follow these electrical safety rules strictly:

1. **Disconnect Power First:** Never wire, re-wire, or move probes while circuits are powered.
2. **Respect 3.3V Logic Limits:**
   - **Never** connect `5V` directly to any ESP8266 GPIO pin or ADS1115 analog input (`A0–A3`).
   - Power ADS1115 `VDD` from `3.3V` when connecting its I²C lines directly to the ESP8266 NodeMCU (`3.3V` logic).
   - NodeMCU I²C commonly uses `D2` (`GPIO4`) for `SDA` and `D1` (`GPIO5`) for `SCL` — verify exact silkscreen pinout on your specific NodeMCU board before connecting.
3. **Treat L05-05 `+5V` Strictly as Supply:** Use a regulated `5V` supply with verified polarity and adequate current for the L05-05 only; do not feed `+5V` into ADS1115 inputs.
4. **Visual & PCB Inspection:** Power off the L05-05 and take clear photos of all terminal labels, connectors, and PCB silkscreen (top and bottom if accessible).
5. **Multimeter Measurements (Meter Isolated from ESP8266/ADS1115):**
   - Power the L05-05 from a safe regulated `+5V DC` supply with nothing connected to ESP8266 or ADS1115.
   - Using a digital multimeter in DC Volts mode, measure any candidate auxiliary/output pins (if present) relative to `GND` at zero load and under a small test load.
   - Confirm peak voltage never exceeds `3.3V` (or `ADS1115 VDD`) and verify polarity and common-mode voltage before considering any ADC connection.
6. **Differential Input Caution:** Do not tie a differential signal to ADS1115 single-ended inputs without confirming common-mode range, polarity, and ground compatibility. If a verified differential output exists within ADS1115 limits, configure ADS1115 differential mode (`A0-A1` or `A2-A3`) explicitly.

---

## 4. Minimum Viable Signal Path Options

Until the L05-05 inspection/measurements are provided, choose among these candidate paths (do not implement firmware until confirmed):

### Option A — Verified L05-05 Analog Output -> ADS1115 -> ESP8266
- **When viable:** Only if L05-05 documentation/measurements confirm a dedicated analog output terminal whose voltage (or scaled voltage via a precision divider) stays safely within `0V` to `VDD (3.3V)` and shares a compatible ground reference.
- **Path:** `Load cell -> L05-05 (verified analog out) -> ADS1115 (VDD 3.3V) -> ESP8266 NodeMCU -> Wi-Fi Dashboard`

### Option B — Verified L05-05 Serial / Digital Output -> ESP8266
- **When viable:** Only if L05-05 exposes UART / RS-232 / RS-485 output documented by the manufacturer.
- **Path:** `Load cell -> L05-05 -> 3.3V-safe level shifter / transceiver -> ESP8266 NodeMCU -> Wi-Fi Dashboard`

### Option C — Dedicated Load-Cell Amplifier/ADC (HX711) -> ESP8266 *(Recommended Fallback if L05-05 Has No Output)*
- **When viable:** If the L05-05 is a standalone panel display with no usable analog or serial output.
- **Hardware change required (requires user confirmation):** Connect the load cell directly to an **HX711** 24-bit bridge ADC/amplifier module (with `VDD`/logic compatible with ESP8266 `3.3V`, or proper level shifting if using 5V analog excitation with split `AVDD`/`DVDD`), instead of trying to read through the L05-05.
- **Alternative with existing ADS1115:** Add an external precision instrumentation amplifier (e.g., `INA125` or `INA333`) between the strain bridge and the `ADS1115`, configured strictly within `3.3V` supply/input bounds.
- **Path:** `Load cell -> HX711 (or Instrumentation Amp + ADS1115) -> ESP8266 NodeMCU -> Wi-Fi Dashboard`

---

## 5. Pre-Acquisition Firmware & Verification Checklist

The pre-verification sketch in [firmware/strain_monitor/strain_monitor.ino](file:///d:/Rcpit/DashBorad%20pro/firmware/strain_monitor/strain_monitor.ino) keeps `SENSOR_PATH_VERIFIED = false` and serves the dashboard from `web_dashboard.h` (generated from `web/index.html` via `scripts/sync_web_header.py`) without performing live strain calculations.

Complete **all** items in this checklist before adding live ADC acquisition or calibration code:

- [ ] **1. L05-05 Photos & Documentation:** Capture clear photos of all sides, terminal blocks, and PCB silkscreen of the **L05-05**, and provide any manufacturer datasheet or wiring manual.
- [ ] **2. Load-Cell Mapping:** Confirm load-cell wire count (4-wire vs. 6-wire) and wire-colour mapping (`E+`, `E−`, `S+`, `S−`, shield).
- [ ] **3. Output Interface Confirmed:** Confirm whether the L05-05 provides a dedicated analog output, UART/RS-232/RS-485 output, or **no** usable output (never assume `IN+`/`IN−` are outputs).
- [ ] **4. Multimeter Voltage & Ground Check (L05-05 Isolated):** With L05-05 powered safely from regulated `+5V DC` and disconnected from ESP8266/ADS1115, measure candidate output pins vs. `GND` at zero load and under load. Confirm voltages stay strictly within `0V–3.3V` (or identify required scaling/level shifting) and verify common-ground compatibility.
- [ ] **5. Signal Path Sign-Off:** Confirm one target signal path (Option A: verified L05-05 analog output -> ADS1115, Option B: verified L05-05 digital output -> ESP8266, or Option C: HX711 / instrumentation amplifier -> ESP8266).
- [ ] **6. Safe 3.3V I²C Bring-Up (No Sensor Connected Yet):** Copy `firmware/strain_monitor/secrets.example.h` to `firmware/strain_monitor/secrets.h`, upload `strain_monitor.ino`, wire ADS1115 `VDD` to `3.3V`, `GND` to `GND`, `SDA` to `D2 (GPIO4)`, `SCL` to `D1 (GPIO5)`, and confirm `0x48` responds in Serial Monitor (`115200` baud) and `/api/status` reports `adc.present: true`.
- [ ] **7. Reference Calibration Data:** Once the verified signal path is connected, record zero-load and at least two known reference loads/strains to compute verified calibration constants (no guessed factors).
