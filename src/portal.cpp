#include "portal.h"
#include <WiFi.h>
#include <WebServer.h>
#include "display.h"

namespace {
WebServer server(80);

const char PAGE[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html>
<head><meta charset="utf-8"><title>Claude Monitor Setup</title></head>
<body>
  <h2>Configuracao Claude Monitor</h2>
  <form method="POST" action="/save">
    <label>Wi-Fi SSID</label><br>
    <input name="ssid" required><br><br>
    <label>Senha Wi-Fi</label><br>
    <input name="password" type="password"><br><br>
    <label>URL da API</label><br>
    <input name="apiUrl" placeholder="http://192.168.0.25:3333" required><br><br>
    <label>Chave da API (x-device-key)</label><br>
    <input name="apiKey" required><br><br>
    <button type="submit">Salvar</button>
  </form>
</body>
</html>
)HTML";
}

namespace portal {

void start(DeviceConfig &cfg) {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASSWORD);

  IPAddress ip = WiFi.softAPIP();
  display::showConfigPortal(ip.toString());

  server.on("/", HTTP_GET, []() {
    server.send(200, "text/html", PAGE);
  });

  server.on("/save", HTTP_POST, [&cfg]() {
    cfg.wifiSsid = server.arg("ssid");
    cfg.wifiPassword = server.arg("password");
    cfg.apiBaseUrl = server.arg("apiUrl");
    cfg.apiKey = server.arg("apiKey");

    config::save(cfg);

    server.send(200, "text/html", "<p>Configuracao salva.<br>Reiniciando dispositivo...</p>");
    delay(1500);
    ESP.restart();
  });

  server.begin();

  while (true) {
    server.handleClient();
    delay(10);
  }
}

}
