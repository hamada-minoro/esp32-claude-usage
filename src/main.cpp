#include <Arduino.h>
#include <WiFi.h>
#include "config.h"
#include "display.h"
#include "button.h"
#include "portal.h"
#include "api_client.h"

namespace {
DeviceConfig deviceConfig;
UsageData usageData;
ScreenMode currentScreen = SCREEN_SESSION;

unsigned long lastApiFetch = 0;
unsigned long lastRender = 0;

void connectWifi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(deviceConfig.wifiSsid.c_str(), deviceConfig.wifiPassword.c_str());

  unsigned long startedAt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startedAt < WIFI_CONNECT_TIMEOUT_MS) {
    delay(250);
  }

  Serial.println(WiFi.status() == WL_CONNECTED ? "WiFi conectado" : "WiFi falhou ao conectar");
}
}

void setup() {
  Serial.begin(115200);

  display::init();
  display::showBootMessage();
  button::init();

  config::load(deviceConfig);

  if (!config::isConfigured(deviceConfig)) {
    portal::start(deviceConfig);  // bloqueia até salvar e reiniciar
  }

  connectWifi();

  usageData.wifiOk = WiFi.status() == WL_CONNECTED;

  if (usageData.wifiOk) {
    Serial.print("IP local: ");
    Serial.println(WiFi.localIP());
    Serial.print("Consultando API em: ");
    Serial.println(deviceConfig.apiBaseUrl);

    bool fetched = api_client::fetchUsage(deviceConfig.apiBaseUrl, deviceConfig.apiKey, usageData);
    Serial.println(fetched ? "Primeira consulta a API: OK" : "Primeira consulta a API: FALHOU");
  }

  lastApiFetch = millis();
  display::render(currentScreen, usageData);
}

void loop() {
  ButtonEvent event = button::update();

  if (event == BUTTON_LONG_PRESS) {
    config::clear();
    delay(300);
    ESP.restart();
  }

  if (event == BUTTON_SHORT_PRESS) {
    currentScreen = static_cast<ScreenMode>((currentScreen + 1) % SCREEN_COUNT);
    display::render(currentScreen, usageData);
  }

  usageData.wifiOk = WiFi.status() == WL_CONNECTED;

  unsigned long now = millis();

  if (now - lastApiFetch > API_INTERVAL_MS) {
    lastApiFetch = now;

    if (usageData.wifiOk) {
      Serial.println("Consulta periodica a API: iniciando...");
      bool fetched = api_client::fetchUsage(deviceConfig.apiBaseUrl, deviceConfig.apiKey, usageData);
      Serial.println(fetched ? "Consulta periodica a API: OK" : "Consulta periodica a API: FALHOU");
    } else {
      usageData.apiOk = false;
    }
  }

  if (now - lastRender > RENDER_INTERVAL_MS) {
    lastRender = now;
    display::render(currentScreen, usageData);
  }
}
