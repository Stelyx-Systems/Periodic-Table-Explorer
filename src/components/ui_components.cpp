#include "components/ui_components.h"

namespace ui {

bool pointInRect(const Rect& rect, int16_t x, int16_t y) {
  return (x >= rect.x && x < (rect.x + rect.w) && y >= rect.y &&
          y < (rect.y + rect.h));
}

void drawButton(DisplayManager& display, const Button& button, uint8_t textSize) {
  display.fillRect(button.bounds.x, button.bounds.y, button.bounds.w,
                   button.bounds.h, button.style.fillColor);
  display.drawRect(button.bounds.x, button.bounds.y, button.bounds.w,
                   button.bounds.h, button.style.borderColor);
  display.drawCenteredText(button.bounds.x + (button.bounds.w / 2),
                           button.bounds.y + 8, button.label,
                           button.style.textColor, textSize,
                           button.style.fillColor);
}

}  // namespace ui