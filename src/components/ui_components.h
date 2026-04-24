#ifndef UI_COMPONENTS_H
#define UI_COMPONENTS_H

#include <Arduino.h>

#include "display/display_manager.h"

namespace ui {

struct Rect {
  int16_t x;
  int16_t y;
  int16_t w;
  int16_t h;
};

struct ButtonStyle {
  uint16_t fillColor;
  uint16_t borderColor;
  uint16_t textColor;
};

struct Button {
  Rect bounds;
  const char* label;
  ButtonStyle style;
};

bool pointInRect(const Rect& rect, int16_t x, int16_t y);
void drawButton(DisplayManager& display, const Button& button,
                uint8_t textSize = 1);

}  // namespace ui

#endif