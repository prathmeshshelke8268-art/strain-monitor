#pragma once

// Copy this file to `firmware/strain_monitor/secrets.h` and fill in your local
// 2.4 GHz Wi-Fi credentials (ESP8266 only supports 2.4 GHz Wi-Fi).
// NEVER commit `secrets.h` to source control.

#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

// Supabase REST API configuration (use publishable key only, never service_role)
#define SUPABASE_URL "https://YOUR_PROJECT_REF.supabase.co"
#define SUPABASE_PUBLISHABLE_KEY "YOUR_SUPABASE_PUBLISHABLE_KEY"
