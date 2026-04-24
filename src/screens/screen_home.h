#ifndef SCREEN_HOME_H
#define SCREEN_HOME_H

#include <Arduino.h>

#include "data/element_store.h"
#include "display/display_manager.h"
#include "touch/touch_manager.h"

namespace ui {

struct HomeScreenResult {
  bool openElement;
};

class HomeScreen {
 public:
  HomeScreen();

  void enter(DisplayManager& display);
  HomeScreenResult update(DisplayManager& display, const TouchEvent& event);
  const ElementData* selectedElement() const;

 private:
  void drawStaticUi(DisplayManager& display);
  void drawInput(DisplayManager& display);
  void drawStatus(DisplayManager& display);
  void appendChar(DisplayManager& display, char c);
  void backspace(DisplayManager& display);
  void clearInput(DisplayManager& display);
  void performSearch(DisplayManager& display);
  char keyAt(int16_t x, int16_t y) const;

  char input_[24];
  uint8_t inputLen_;
  char status_[30];
  bool searchReady_;
  bool sdAvailable_;
  ElementData selectedElement_;
  bool hasSelectedElement_;
  uint32_t lastTapMs_;
};

}  // namespace ui

#endif
