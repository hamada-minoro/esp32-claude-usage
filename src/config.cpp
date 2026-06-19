#include "config.h"
#include <Preferences.h>

namespace {
Preferences prefs;
constexpr char NAMESPACE[] = "claudemon";
}

namespace config {

void load(DeviceConfig &cfg) {
  prefs.begin(NAMESPACE, true);
  cfg.wifiSsid = prefs.getString("ssid", "");
  cfg.wifiPassword = prefs.getString("pass", "");
  cfg.apiBaseUrl = prefs.getString("apiUrl", "");
  cfg.apiKey = prefs.getString("apiKey", "");
  prefs.end();
}

void save(const DeviceConfig &cfg) {
  prefs.begin(NAMESPACE, false);
  prefs.putString("ssid", cfg.wifiSsid);
  prefs.putString("pass", cfg.wifiPassword);
  prefs.putString("apiUrl", cfg.apiBaseUrl);
  prefs.putString("apiKey", cfg.apiKey);
  prefs.end();
}

void clear() {
  prefs.begin(NAMESPACE, false);
  prefs.clear();
  prefs.end();
}

bool isConfigured(const DeviceConfig &cfg) {
  return cfg.wifiSsid.length() > 0 && cfg.apiBaseUrl.length() > 0 && cfg.apiKey.length() > 0;
}

}
