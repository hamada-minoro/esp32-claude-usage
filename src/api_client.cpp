#include "api_client.h"
#include <Arduino.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

namespace {
String buildUsageUrl(const String &apiBaseUrl) {
  String url = apiBaseUrl;
  if (url.indexOf("/usage") != -1) {
    return url;
  }
  if (!url.endsWith("/")) {
    url += "/";
  }
  url += "usage";
  return url;
}
}

namespace api_client {

bool fetchUsage(const String &apiBaseUrl, const String &apiKey, UsageData &outData) {
  HTTPClient http;
  http.begin(buildUsageUrl(apiBaseUrl));
  http.setTimeout(5000);
  http.addHeader("x-device-key", apiKey);

  int statusCode = http.GET();

  if (statusCode <= 0) {
    http.end();
    outData.apiOk = false;
    return false;
  }

  String body = http.getString();
  http.end();

  JsonDocument doc;
  DeserializationError parseError = deserializeJson(doc, body);

  if (parseError) {
    outData.apiOk = false;
    return false;
  }

  bool ok = doc["ok"] | false;
  outData.apiOk = ok;

  if (!ok) {
    return false;
  }

  JsonObject lcd = doc["display"];
  outData.sessionLine1 = lcd["sessionLine1"].as<String>();
  outData.weekLine1 = lcd["weekLine1"].as<String>();
  outData.weekLine2 = lcd["weekLine2"].as<String>();
  outData.resetLine2 = lcd["resetLine2"].as<String>();

  outData.serverEpoch = doc["serverEpoch"] | 0L;
  outData.sessionResetAtEpoch = doc["session"]["resetAtEpoch"] | 0L;
  outData.fetchedAtMillis = millis();
  outData.ok = true;

  return true;
}

}
