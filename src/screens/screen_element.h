#ifndef SCREEN_ELEMENT_H
#define SCREEN_ELEMENT_H

#include <Arduino.h>

#include "data/element_store.h"
#include "display/display_manager.h"
#include "touch/touch_manager.h"

namespace ui {

struct ElementScreenResult {
  bool back;
};

class ElementScreen {
 public:
  ElementScreen();

  void enter(DisplayManager& display, const ElementData* element);
  ElementScreenResult update(DisplayManager& display, const TouchEvent& event);

 private:
  bool inBackButton(int16_t x, int16_t y) const;
  bool inMoreButton(int16_t x, int16_t y) const;
  void drawFooterButtons(DisplayManager& display) const;
  void drawStaticUi(DisplayManager& display);
  void drawElement(DisplayManager& display);
  void drawRow(DisplayManager& display, int16_t y, const char* label,
               const char* value);

  const ElementData* element_;
  uint8_t page_;
};

}  // namespace ui

#endif
