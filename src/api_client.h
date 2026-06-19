#pragma once

#include <Arduino.h>
#include "display.h"

namespace api_client {
// Faz GET <apiBaseUrl>/usage, parseia o JSON e atualiza outData.
// Retorna false em qualquer falha de rede, HTTP ou parsing (outData.apiOk fica false).
bool fetchUsage(const String &apiBaseUrl, UsageData &outData);
}
