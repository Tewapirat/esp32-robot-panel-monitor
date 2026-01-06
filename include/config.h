// include/config.h
#pragma once

#ifdef PANEL_LENGTH_VERTICAL
#undef PANEL_LENGTH_VERTICAL
#endif
#ifdef PANEL_LENGTH_HORIZONTAL
#undef PANEL_LENGTH_HORIZONTAL
#endif

// ================= WiFi =================
constexpr const char* WIFI_SSID = "SolarCounter";
constexpr const char* WIFI_PASS = "12345678";

// ================= OLED =================
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
#define OLED_ADDR     0x3C

// ================= Sensor Pins =================
constexpr int PIN_PROX_FRONT = 4;
constexpr int PIN_PROX_BACK  = 5;

// ================= Panel length =================
constexpr float PANEL_LENGTH_VERTICAL   = 1.11f;
constexpr float PANEL_LENGTH_HORIZONTAL = 2.44f;

// ================= Time =================
constexpr unsigned long STEP_TIMEOUT_MS    = 5000;
constexpr unsigned long DISPLAY_REFRESH_MS = 100;
