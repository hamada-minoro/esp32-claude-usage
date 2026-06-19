#include "button.h"
#include <Arduino.h>
#include "config.h"

namespace {
bool wasPressed = false;
bool longPressFired = false;
unsigned long pressStartedAt = 0;
unsigned long lastChangeAt = 0;
}

namespace button {

void init() {
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  Serial.print("Botao - estado inicial do pino ");
  Serial.print(PIN_BUTTON);
  Serial.print(": ");
  Serial.println(digitalRead(PIN_BUTTON) == LOW ? "LOW (pressionado?)" : "HIGH (solto, esperado em repouso)");
}

ButtonEvent update() {
  bool pressed = digitalRead(PIN_BUTTON) == LOW;
  unsigned long now = millis();

  if (pressed && !wasPressed && now - lastChangeAt > BUTTON_DEBOUNCE_MS) {
    wasPressed = true;
    longPressFired = false;
    pressStartedAt = now;
    lastChangeAt = now;
    Serial.println("Botao: pressionado");
    return BUTTON_NONE;
  }

  if (pressed && wasPressed && !longPressFired && now - pressStartedAt > BUTTON_LONG_PRESS_MS) {
    longPressFired = true;
    Serial.println("Botao: clique longo detectado");
    return BUTTON_LONG_PRESS;
  }

  if (!pressed && wasPressed) {
    wasPressed = false;
    lastChangeAt = now;
    if (!longPressFired) {
      Serial.println("Botao: clique curto -> proxima tela");
      return BUTTON_SHORT_PRESS;
    }
  }

  return BUTTON_NONE;
}

}
