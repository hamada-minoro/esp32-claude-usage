#pragma once

#include <Arduino.h>

enum ScreenMode {
  SCREEN_SESSION = 0,
  SCREEN_WEEK = 1,
  SCREEN_RESET = 2,
  SCREEN_STATUS = 3,
  SCREEN_COUNT = 4
};

// A maioria das linhas já vêm formatadas (até 16 colunas) no payload "display" da API.
// O countdown da sessão é a exceção: a API manda o epoch bruto do reset (resetAtEpoch)
// e o ESP32 calcula localmente, com segundos, para dar a sensação de relógio "vivo"
// entre as consultas (que agora só ocorrem a cada 120s).
struct UsageData {
  bool ok = false;
  bool wifiOk = false;
  bool apiOk = false;
  String sessionLine1 = "SS --";
  String weekLine1 = "SM --";
  String weekLine2 = "RST --D--H";
  String resetLine2 = "SM RST --D--H";

  long sessionResetAtEpoch = 0;
  long serverEpoch = 0;
  unsigned long fetchedAtMillis = 0;
};

namespace display {
void init();
void showBootMessage();
void showConfigPortal(const String &ip);
void render(ScreenMode screen, const UsageData &data);
}
