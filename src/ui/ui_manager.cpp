#include "ui/ui_manager.h"

namespace ui {

UiManager::UiManager()
  : state_(HOME_SCREEN),
      display_(),
      touch_(),
      homeScreen_(),
      elementScreen_() {}

void UiManager::begin() {
  Serial.begin(115200);
  Serial.println("BOOT");

  display_.begin(1);
  touch_.begin(display_.width(), display_.height());

  state_ = HOME_SCREEN;
  homeScreen_.enter(display_);
}

void UiManager::update() {
  TouchEvent event = touch_.update();

  if (state_ == HOME_SCREEN) {
    HomeScreenResult result = homeScreen_.update(display_, event);
    if (result.openElement) {
      Serial.println("GO");
      const ElementData* selected = homeScreen_.selectedElement();
      if (selected != NULL) {
        Serial.println("OPEN");
        state_ = ELEMENT_SCREEN;
        elementScreen_.enter(display_, selected);
      } else {
        Serial.println("MISS");
      }
    }
    return;
  }

  if (state_ == ELEMENT_SCREEN) {
    ElementScreenResult result = elementScreen_.update(display_, event);
    if (result.back) {
      state_ = HOME_SCREEN;
      homeScreen_.enter(display_);
    }
  }
}

}  // namespace ui
