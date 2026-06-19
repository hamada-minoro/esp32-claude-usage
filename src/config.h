#pragma once

#include <Arduino.h>

// LCD1602 I2C (módulo PCF8574)
constexpr int PIN_LCD_SDA = 21;
constexpr int PIN_LCD_SCL = 22;
constexpr uint8_t LCD_I2C_ADDR = 0x27;

// Botão físico. GPIO 14 evita pinos de boot strapping do ESP32.
constexpr int PIN_BUTTON = 14;

// 120s reduz o consumo de tokens na conta Claude (cada consulta da API gasta 1 token mínimo).
constexpr unsigned long API_INTERVAL_MS = 120000;
constexpr unsigned long RENDER_INTERVAL_MS = 1000;
constexpr unsigned long BUTTON_DEBOUNCE_MS = 250;
constexpr unsigned long BUTTON_LONG_PRESS_MS = 5000;
constexpr unsigned long WIFI_CONNECT_TIMEOUT_MS = 15000;

constexpr char AP_SSID[] = "ClaudeMonitor-Setup";
constexpr char AP_PASSWORD[] = "claude123";

struct DeviceConfig {
  String wifiSsid;
  String wifiPassword;
  String apiBaseUrl;
  String apiKey;
};

namespace config {
void load(DeviceConfig &cfg);
void save(const DeviceConfig &cfg);
void clear();
bool isConfigured(const DeviceConfig &cfg);
}
