#include "ui/ui_manager.h"

namespace ui {

UiManager::UiManager()
  : state_(HOME_SCREEN),
      display_(),
      touch_(),
      homeScreen_(),
      elementScreen_() {}

void UiManager::begin() {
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
      const ElementData* selected = homeScreen_.selectedElement();
      if (selected != NULL) {
        state_ = ELEMENT_SCREEN;
        elementScreen_.enter(display_, selected);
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
