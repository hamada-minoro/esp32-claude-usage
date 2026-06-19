#pragma once

enum ButtonEvent {
  BUTTON_NONE,
  BUTTON_SHORT_PRESS,
  BUTTON_LONG_PRESS
};

namespace button {
void init();
ButtonEvent update();
}
