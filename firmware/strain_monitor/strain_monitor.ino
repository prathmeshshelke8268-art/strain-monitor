/*
 * Strain Monitor — ESP8266 NodeMCU Backend Firmware
 *
 * SAFETY NOTICE:
 *   The L05-05 output interface is NOT verified yet. Its IN+ and IN- terminals
 *   are labelled as differential INPUTS, not outputs. Do NOT connect L05-05
 *   terminals to ADS1115 analog inputs or ESP8266 GPIO until electrical checks
 *   in docs/hardware-interface-decision.md are completed.
 *
 *   Confirmed I2C bench test wiring (ADS1115 @ 0x48):
 *     ADS1115 VDD  -> ESP8266 3V3 (never 5V)
 *     ADS1115 GND  -> ESP8266 GND
 *     ADS1115 SDA  -> ESP8266 D2 / GPIO4
 *     ADS1115 SCL  -> ESP8266 D1 / GPIO5
 *     ADS1115 ADDR -> GND
 *
 * Required Arduino IDE setup:
 *   - Board package: esp8266 by ESP8266 Community (NodeMCU 1.0 (ESP-12E Module))
 *   - Libraries (Arduino Library Manager):
 *       * Adafruit ADS1X15
 *       * Adafruit BusIO
 *       * ArduinoJson (v6 or v7)
 *
 * Before compiling:
 *   1. Copy `secrets.example.h` to `secrets.h` in this folder and set Wi-Fi credentials.
 *   2. Regenerate `web_dashboard.h` whenever `web/index.html` changes:
 *        .venv\Scripts\python.exe scripts\sync_web_header.py
 */

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <Wire.h>
#include <Adafruit_ADS1X15.h>
#include <ArduinoJson.h>

#include "secrets.h"
#include "web_dashboard.h"

namespace {
constexpr uint32_t SERIAL_BAUD = 115200;
constexpr uint16_t HTTP_PORT = 80;
constexpr char MDNS_HOSTNAME[] = "strainmonitor";

// NodeMCU I2C pins (3.3V logic only — never apply 5V to GPIO or ADS1115 inputs)
constexpr uint8_t I2C_SDA_PIN = 4;  // NodeMCU D2 / GPIO4
constexpr uint8_t I2C_SCL_PIN = 5;  // NodeMCU D1 / GPIO5
constexpr uint8_t ADS1115_I2C_ADDR = 0x48;

constexpr uint32_t I2C_PROBE_INTERVAL_MS = 2000;
constexpr uint32_t WIFI_RETRY_INTERVAL_MS = 10000;
constexpr uint32_t CLOUD_SYNC_INTERVAL_MS = 1500;
constexpr uint16_t HTTP_CLIENT_TIMEOUT_MS = 2500;
constexpr uint16_t DASHBOARD_POLL_MS = 500;
constexpr char DEVICE_ID[] = "esp8266-strain-01";

// Safety & verification gates: must stay false until hardware & calibration are verified.
constexpr bool SENSOR_PATH_VERIFIED = false;
constexpr bool CALIBRATION_VERIFIED = false;

// Calibration & tare state (no fabricated constants; populated only after measured calibration).
constexpr double CALIBRATION_SLOPE_UE_PER_V = 0.0;
constexpr double CALIBRATION_OFFSET_UE = 0.0;

struct SensorValidity {
  bool valid;
  const char* message;
};

struct StrainSample {
  bool valid;
  uint32_t timestampMs;
  int16_t rawAdc;
  float voltage;
  double strainMicrostrain;
  const char* message;
};

ESP8266WebServer server(HTTP_PORT);
Adafruit_ADS1115 ads;

bool adsPresent = false;
bool adsInitialized = false;
bool httpServerStarted = false;
bool mdnsStarted = false;
double tareOffsetMicrostrain = 0.0;
uint32_t lastI2cProbeMs = 0;
uint32_t lastWifiCheckMs = 0;
uint32_t lastCloudSyncMs = 0;
bool lastWifiConnected = false;

// -----------------------------------------------------------------------------
// 1. ADC Detection
// -----------------------------------------------------------------------------
void scanI2cBusSerial() {
  Serial.println(F("[I2C] Scanning bus (SDA=GPIO4/D2, SCL=GPIO5/D1)..."));
  uint8_t foundCount = 0;
  for (uint8_t addr = 0x08; addr <= 0x77; ++addr) {
    Wire.beginTransmission(addr);
    uint8_t err = Wire.endTransmission();
    if (err == 0) {
      Serial.printf("[I2C] Device responded at 0x%02X\n", addr);
      ++foundCount;
    }
  }
  if (foundCount == 0) {
    Serial.println(F("[I2C] No I2C devices detected."));
  }
}

void detectAds1115() {
  Wire.beginTransmission(ADS1115_I2C_ADDR);
  uint8_t err = Wire.endTransmission();
  bool nowPresent = (err == 0);

  if (nowPresent && !adsPresent) {
    adsInitialized = ads.begin(ADS1115_I2C_ADDR, &Wire);
    Serial.printf("[ADC] ADS1115 detected at 0x%02X (begin=%s)\n",
                  ADS1115_I2C_ADDR,
                  adsInitialized ? "OK" : "FAILED");
  } else if (!nowPresent && adsPresent) {
    adsInitialized = false;
    Serial.printf("[ADC] ADS1115 disconnected at 0x%02X (err=%u)\n",
                  ADS1115_I2C_ADDR,
                  err);
  } else if (nowPresent && !adsInitialized) {
    adsInitialized = ads.begin(ADS1115_I2C_ADDR, &Wire);
  }
  adsPresent = nowPresent;
}

bool isAdcOnline() {
  return adsPresent && adsInitialized;
}

// -----------------------------------------------------------------------------
// 2. Sensor Validity
// -----------------------------------------------------------------------------
SensorValidity evaluateSensorValidity() {
  if (!SENSOR_PATH_VERIFIED) {
    return {false, "L05-05 output interface not verified yet"};
  }
  if (!isAdcOnline()) {
    return {false, "ADS1115 not detected at 0x48"};
  }
  if (!CALIBRATION_VERIFIED) {
    return {false, "Calibration not completed yet"};
  }
  return {true, "Live sensor signal verified"};
}

// -----------------------------------------------------------------------------
// 3. ADC Raw Acquisition & Voltage Conversion (Gated)
// -----------------------------------------------------------------------------
bool readRawAdcCounts(int16_t& outCounts) {
  if (!SENSOR_PATH_VERIFIED || !isAdcOnline()) {
    return false;
  }
  // Placeholder: channel configuration (single-ended vs differential) will be
  // enabled only after the L05-05 output or alternative amplifier path is verified.
  (void)outCounts;
  return false;
}

float rawCountsToVoltage(int16_t rawCounts) {
  return ads.computeVolts(rawCounts);
}

// -----------------------------------------------------------------------------
// 4. Calibration & Tare Offset (Gated)
// -----------------------------------------------------------------------------
bool applyCalibrationAndTare(float voltageVolts, double& outMicrostrain) {
  if (!SENSOR_PATH_VERIFIED || !CALIBRATION_VERIFIED) {
    return false;
  }
  outMicrostrain = (CALIBRATION_SLOPE_UE_PER_V * static_cast<double>(voltageVolts)) +
                   CALIBRATION_OFFSET_UE - tareOffsetMicrostrain;
  return true;
}

StrainSample acquireStrainSample() {
  StrainSample sample{};
  sample.timestampMs = millis();

  SensorValidity validity = evaluateSensorValidity();
  if (!validity.valid) {
    sample.valid = false;
    sample.message = validity.message;
    return sample;
  }

  int16_t rawCounts = 0;
  if (!readRawAdcCounts(rawCounts)) {
    sample.valid = false;
    sample.message = "ADC acquisition failed or disabled";
    return sample;
  }

  float volts = rawCountsToVoltage(rawCounts);
  double microstrain = 0.0;
  if (!applyCalibrationAndTare(volts, microstrain)) {
    sample.valid = false;
    sample.message = "Calibration constants not verified";
    return sample;
  }

  sample.valid = true;
  sample.rawAdc = rawCounts;
  sample.voltage = volts;
  sample.strainMicrostrain = microstrain;
  sample.message = "OK";
  return sample;
}

bool performHardwareTare(const char*& outMessage) {
  SensorValidity validity = evaluateSensorValidity();
  if (!validity.valid) {
    outMessage = "Tare rejected: sensor signal path is not verified.";
    return false;
  }

  // Acquire un-tared sample by temporarily resetting offset on verified path.
  double previousOffset = tareOffsetMicrostrain;
  tareOffsetMicrostrain = 0.0;
  StrainSample sample = acquireStrainSample();
  if (!sample.valid) {
    tareOffsetMicrostrain = previousOffset;
    outMessage = sample.message;
    return false;
  }

  tareOffsetMicrostrain = sample.strainMicrostrain;
  outMessage = "Tare offset applied";
  return true;
}

// -----------------------------------------------------------------------------
// 5. JSON Serialization & HTTP Server
// -----------------------------------------------------------------------------
void sendJsonResponse(int httpCode, const JsonDocument& doc) {
  String payload;
  serializeJson(doc, payload);
  server.sendHeader("Cache-Control", "no-store");
  server.send(httpCode, "application/json; charset=utf-8", payload);
}

void buildStatusJson(JsonDocument& doc) {
#if ARDUINOJSON_VERSION_MAJOR >= 7
  JsonObject adcObj = doc["adc"].to<JsonObject>();
  JsonObject sensorObj = doc["sensor"].to<JsonObject>();
#else
  JsonObject adcObj = doc.createNestedObject("adc");
  JsonObject sensorObj = doc.createNestedObject("sensor");
#endif

  bool wifiConnected = (WiFi.status() == WL_CONNECTED);
  SensorValidity validity = evaluateSensorValidity();

  doc["controller"] = "online";
  doc["wifi"] = wifiConnected;
  doc["ip"] = wifiConnected ? WiFi.localIP().toString() : "";
  doc["refreshRate"] = DASHBOARD_POLL_MS;

  adcObj["present"] = isAdcOnline();
  adcObj["type"] = "ADS1115";
  adcObj["i2cAddress"] = "0x48";

  sensorObj["valid"] = validity.valid;
  sensorObj["message"] = validity.message;
}

void buildDataJson(JsonDocument& doc, const StrainSample& sample) {
  doc["timestamp"] = sample.timestampMs;
  doc["valid"] = sample.valid;
  doc["simulated"] = false;
  doc["unit"] = "με";

  if (sample.valid) {
    doc["rawAdc"] = sample.rawAdc;
    doc["voltage"] = sample.voltage;
    doc["strainMicrostrain"] = sample.strainMicrostrain;
  } else {
    doc["message"] = sample.message;
  }
}

void buildTareJson(JsonDocument& doc, bool ok, const char* message) {
  doc["ok"] = ok;
  doc["message"] = message;
}

void handleRoot() {
  server.sendHeader("Cache-Control", "no-store");
  server.send_P(200, "text/html; charset=utf-8", WEB_DASHBOARD_HTML);
}

void handleApiStatus() {
#if ARDUINOJSON_VERSION_MAJOR >= 7
  JsonDocument doc;
#else
  StaticJsonDocument<384> doc;
#endif
  buildStatusJson(doc);
  sendJsonResponse(200, doc);
}

void handleApiData() {
#if ARDUINOJSON_VERSION_MAJOR >= 7
  JsonDocument doc;
#else
  StaticJsonDocument<320> doc;
#endif
  StrainSample sample = acquireStrainSample();
  buildDataJson(doc, sample);
  sendJsonResponse(200, doc);
}

void handleApiTare() {
#if ARDUINOJSON_VERSION_MAJOR >= 7
  JsonDocument doc;
#else
  StaticJsonDocument<256> doc;
#endif
  const char* msg = nullptr;
  bool ok = performHardwareTare(msg);
  buildTareJson(doc, ok, msg ? msg : "Tare failed");
  sendJsonResponse(ok ? 200 : 409, doc);
}

void handleNotFound() {
  server.sendHeader("Cache-Control", "no-store");
  server.send(404, "application/json; charset=utf-8", "{\"error\":\"Not found\"}");
}

// -----------------------------------------------------------------------------
// 6. Wi-Fi Connection Management (Non-Blocking Loop)
// -----------------------------------------------------------------------------
void onWifiConnected() {
  Serial.printf("[WiFi] Connected. Dashboard URL: http://%s/\n",
                WiFi.localIP().toString().c_str());

  if (!httpServerStarted) {
    server.begin();
    httpServerStarted = true;
    Serial.println(F("Server started on port 80"));
  }

  if (!mdnsStarted) {
    if (MDNS.begin(MDNS_HOSTNAME)) {
      MDNS.addService("http", "tcp", HTTP_PORT);
      mdnsStarted = true;
      Serial.printf("[mDNS] Responder started: http://%s.local/\n", MDNS_HOSTNAME);
    } else {
      Serial.println(F("[mDNS] Failed to start responder."));
    }
  }
}

void connectWifiInitial() {
  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.printf("[WiFi] Connecting to SSID: %s\n", WIFI_SSID);

  const uint32_t startMs = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - startMs) < 12000) {
    delay(250);
    Serial.print('.');
  }
  Serial.println();

  lastWifiConnected = (WiFi.status() == WL_CONNECTED);
  if (lastWifiConnected) {
    onWifiConnected();
  } else {
    Serial.println(F("[WiFi] Initial connection pending; non-blocking retry active in loop()."));
  }
}

void maintainWifiConnection(uint32_t nowMs) {
  bool connected = (WiFi.status() == WL_CONNECTED);
  if (connected && !lastWifiConnected) {
    onWifiConnected();
  } else if (!connected && lastWifiConnected) {
    Serial.println(F("[WiFi] Connection lost."));
    if (mdnsStarted) {
      MDNS.end();
      mdnsStarted = false;
    }
  }
  lastWifiConnected = connected;

  if (!connected && (nowMs - lastWifiCheckMs >= WIFI_RETRY_INTERVAL_MS)) {
    lastWifiCheckMs = nowMs;
    Serial.println(F("[WiFi] Attempting non-blocking reconnect..."));
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  }
}
// -----------------------------------------------------------------------------
// 7. Cloud Sync (Supabase REST API — Non-Blocking Timer)
// -----------------------------------------------------------------------------
void postCloudReading(WiFiClientSecure& client, const StrainSample& sample) {
#if ARDUINOJSON_VERSION_MAJOR >= 7
  JsonDocument doc;
#else
  StaticJsonDocument<384> doc;
#endif

  doc["device_id"] = DEVICE_ID;
  doc["ip_address"] = WiFi.localIP().toString();
  doc["adc_present"] = isAdcOnline();
  doc["sensor_valid"] = sample.valid;
  doc["status_message"] = sample.message ? sample.message : "Unknown";

  if (sample.valid) {
    doc["raw_adc"] = sample.rawAdc;
    doc["voltage"] = sample.voltage;
    doc["strain_microstrain"] = sample.strainMicrostrain;
  } else {
    doc["raw_adc"] = nullptr;
    doc["voltage"] = nullptr;
    doc["strain_microstrain"] = nullptr;
  }

  String body;
  serializeJson(doc, body);

  HTTPClient http;
  http.setTimeout(HTTP_CLIENT_TIMEOUT_MS);
  String url = String(SUPABASE_URL) + "/rest/v1/strain_readings";
  if (http.begin(client, url)) {
    http.addHeader("apikey", SUPABASE_PUBLISHABLE_KEY);
    http.addHeader("Authorization", String("Bearer ") + SUPABASE_PUBLISHABLE_KEY);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("Prefer", "return=minimal");

    int code = http.POST(body);
    if (code < 200 || code >= 300) {
      String errBody = http.getString();
      Serial.printf("[Cloud] POST strain_readings failed (HTTP %d): %s\n", code, errBody.c_str());
    }
    http.end();
  } else {
    Serial.println(F("[Cloud] Unable to begin HTTPS POST strain_readings."));
  }
}

void clearCloudTareFlag(WiFiClientSecure& client) {
  HTTPClient http;
  http.setTimeout(HTTP_CLIENT_TIMEOUT_MS);
  String url = String(SUPABASE_URL) + "/rest/v1/device_control?id=eq.1";
  if (http.begin(client, url)) {
    http.addHeader("apikey", SUPABASE_PUBLISHABLE_KEY);
    http.addHeader("Authorization", String("Bearer ") + SUPABASE_PUBLISHABLE_KEY);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("Prefer", "return=minimal");

    int code = http.sendRequest("PATCH", "{\"tare_requested\":false}");
    if (code < 200 || code >= 300) {
      String errBody = http.getString();
      Serial.printf("[Cloud] PATCH device_control failed (HTTP %d): %s\n", code, errBody.c_str());
    }
    http.end();
  }
}

void pollCloudTareControl(WiFiClientSecure& client) {
  HTTPClient http;
  http.setTimeout(HTTP_CLIENT_TIMEOUT_MS);
  String url = String(SUPABASE_URL) + "/rest/v1/device_control?id=eq.1&select=tare_requested";
  if (!http.begin(client, url)) {
    return;
  }

  http.addHeader("apikey", SUPABASE_PUBLISHABLE_KEY);
  http.addHeader("Authorization", String("Bearer ") + SUPABASE_PUBLISHABLE_KEY);
  int code = http.GET();
  if (code >= 200 && code < 300) {
    String resp = http.getString();
    http.end();

#if ARDUINOJSON_VERSION_MAJOR >= 7
    JsonDocument ctrlDoc;
#else
    StaticJsonDocument<192> ctrlDoc;
#endif
    DeserializationError err = deserializeJson(ctrlDoc, resp);
    if (!err) {
      JsonArray arr = ctrlDoc.as<JsonArray>();
      if (!arr.isNull() && arr.size() > 0 && arr[0]["tare_requested"] == true) {
        const char* tareMsg = nullptr;
        bool tareOk = performHardwareTare(tareMsg);
        Serial.printf("[Cloud] Remote tare_requested=true -> %s (%s)\n",
                      tareOk ? "OK" : "REJECTED",
                      tareMsg ? tareMsg : "");
        clearCloudTareFlag(client);
      }
    }
  } else {
    http.end();
  }
}

void syncCloudSupabase(uint32_t nowMs) {
  if (WiFi.status() != WL_CONNECTED) return;
  if (strlen(SUPABASE_URL) == 0 || strlen(SUPABASE_PUBLISHABLE_KEY) == 0) return;
  if (nowMs - lastCloudSyncMs < CLOUD_SYNC_INTERVAL_MS) return;

  lastCloudSyncMs = nowMs;

  WiFiClientSecure client;
  client.setInsecure();
  client.setTimeout(HTTP_CLIENT_TIMEOUT_MS);

  StrainSample sample = acquireStrainSample();
  postCloudReading(client, sample);

  // Service local clients between HTTPS requests so local UI stays responsive
  if (httpServerStarted) {
    server.handleClient();
  }

  pollCloudTareControl(client);
}
}  // namespace

void setup() {
  Serial.begin(SERIAL_BAUD);
  delay(200);
  Serial.println();
  Serial.println(F("=== Strain Monitor ESP8266 Backend ==="));
  Serial.printf("[GATE] SENSOR_PATH_VERIFIED=%s, CALIBRATION_VERIFIED=%s\n",
                SENSOR_PATH_VERIFIED ? "true" : "false",
                CALIBRATION_VERIFIED ? "true" : "false");

  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  scanI2cBusSerial();
  detectAds1115();

  server.on("/", HTTP_GET, handleRoot);
  server.on("/index.html", HTTP_GET, handleRoot);
  server.on("/api/status", HTTP_GET, handleApiStatus);
  server.on("/api/data", HTTP_GET, handleApiData);
  server.on("/api/tare", HTTP_POST, handleApiTare);
  server.onNotFound(handleNotFound);

  connectWifiInitial();
}

void loop() {
  if (httpServerStarted) {
    server.handleClient();
  }
  if (mdnsStarted && WiFi.status() == WL_CONNECTED) {
    MDNS.update();
  }

  const uint32_t now = millis();
  if (now - lastI2cProbeMs >= I2C_PROBE_INTERVAL_MS) {
    lastI2cProbeMs = now;
    detectAds1115();
  }

  maintainWifiConnection(now);
  syncCloudSupabase(now);
}
