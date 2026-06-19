#include "display.h"
#include <LiquidCrystal_I2C.h>
#include "config.h"

namespace {
LiquidCrystal_I2C lcd(LCD_I2C_ADDR, 16, 2);

// 0xFF é o caractere "bloco sólido" no charset padrão (A00) da ROM do HD44780.
// A API manda a barra de progresso usando '#' como marcador; aqui a gente
// troca cada '#' pelo bloco sólido nativo do LCD, sem precisar de caractere customizado.
constexpr uint8_t LCD_SOLID_BLOCK = 0xFF;

void printLine(int row, String text) {
  if (text.length() > 16) {
    text = text.substring(0, 16);
  }
  while (text.length() < 16) {
    text += " ";
  }

  lcd.setCursor(0, row);
  for (size_t i = 0; i < text.length(); i++) {
    char c = text[i];
    if (c == '#') {
      lcd.write(LCD_SOLID_BLOCK);
    } else {
      lcd.write(c);
    }
  }
}

String formatHms(long totalSeconds) {
  if (totalSeconds < 0) {
    totalSeconds = 0;
  }

  long hours = totalSeconds / 3600;
  long minutes = (totalSeconds % 3600) / 60;
  long seconds = totalSeconds % 60;

  char buf[12];
  snprintf(buf, sizeof(buf), "%02ld:%02ld:%02ld", hours, minutes, seconds);
  return String(buf);
}

// Estima o relógio atual a partir do epoch que veio na última resposta da API
// (serverEpoch) somado ao tempo local decorrido desde aquela consulta (millis()).
// Não depende de NTP: só precisa da diferença, não da hora real.
long sessionSecondsRemaining(const UsageData &data) {
  if (data.serverEpoch == 0) {
    return 0;
  }

  long elapsedSinceFetch = (millis() - data.fetchedAtMillis) / 1000;
  long estimatedNowEpoch = data.serverEpoch + elapsedSinceFetch;
  long remaining = data.sessionResetAtEpoch - estimatedNowEpoch;

  return remaining > 0 ? remaining : 0;
}
}

namespace display {

void init() {
  lcd.init();
  lcd.backlight();
}

void showBootMessage() {
  printLine(0, "CLAUDE MONITOR");
  printLine(1, "LCD OK");
}

void showConfigPortal(const String &ip) {
  printLine(0, "CONFIG WIFI");
  printLine(1, ip);
}

void render(ScreenMode screen, const UsageData &data) {
  switch (screen) {
    case SCREEN_SESSION:
      printLine(0, data.sessionLine1);
      printLine(1, "RST " + formatHms(sessionSecondsRemaining(data)));
      break;
    case SCREEN_WEEK:
      printLine(0, data.weekLine1);
      printLine(1, data.weekLine2);
      break;
    case SCREEN_RESET:
      printLine(0, "SS RST " + formatHms(sessionSecondsRemaining(data)));
      printLine(1, data.resetLine2);
      break;
    case SCREEN_STATUS:
    default:
      printLine(0, data.wifiOk ? "WIFI OK" : "WIFI ERRO");
      printLine(1, data.apiOk ? "API OK" : "API ERRO");
      break;
  }
}

}
