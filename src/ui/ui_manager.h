#ifndef UI_MANAGER_H
#define UI_MANAGER_H

#include <Arduino.h>

#include "data/element_store.h"
#include "display/display_manager.h"
#include "screens/screen_element.h"
#include "screens/screen_home.h"
#include "touch/touch_manager.h"

namespace ui {

enum ScreenState {
  HOME_SCREEN = 0,
  ELEMENT_SCREEN
};

class UiManager {
 public:
  UiManager();

  void begin();
  void update();

 private:
  ScreenState state_;

  DisplayManager display_;
  TouchManager touch_;
  HomeScreen homeScreen_;
  ElementScreen elementScreen_;
};

}  // namespace ui

#endif
