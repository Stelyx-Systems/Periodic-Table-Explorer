#ifndef TOUCH_MANAGER_H
#define TOUCH_MANAGER_H

#include <Arduino.h>
#include <TouchScreen.h>

namespace ui {

struct TouchEvent {
  bool touched;
  bool tap;

  int16_t x;
  int16_t y;
};

class TouchManager {
 public:
  TouchManager();

  void begin(int16_t screenW, int16_t screenH);
  TouchEvent update();

 private:
  void mapToScreen(const TSPoint& p, int16_t& x, int16_t& y) const;

  TouchScreen ts_;

  int16_t screenW_;
  int16_t screenH_;

  bool lastTouched_;
  int16_t lastX_;
  int16_t lastY_;
  int16_t startX_;
  int16_t startY_;
  uint32_t touchStartMs_;
  bool gestureMoved_;
};

}  // namespace ui

#endif
