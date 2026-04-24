#include <Arduino.h>

#include "ui/ui_manager.h"

ui::UiManager uiManager;

void setup() {
  uiManager.begin();
}

void loop() { uiManager.update(); }
