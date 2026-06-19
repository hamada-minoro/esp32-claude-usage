#pragma once

#include "config.h"

namespace portal {
// Cria o AP de configuração e bloqueia atendendo requisições HTTP
// até o usuário salvar Wi-Fi + URL da API. Reinicia o ESP32 ao salvar.
void start(DeviceConfig &cfg);
}
