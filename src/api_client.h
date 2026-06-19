#pragma once

#include <Arduino.h>
#include "display.h"

namespace api_client {
// Faz GET <apiBaseUrl>/usage com o header x-device-key, parseia o JSON e atualiza outData.
// Retorna false em qualquer falha de rede, HTTP, autenticacao ou parsing (outData.apiOk fica false).
bool fetchUsage(const String &apiBaseUrl, const String &apiKey, UsageData &outData);
}
