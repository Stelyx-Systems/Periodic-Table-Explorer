#include "touch/touch_manager.h"

namespace {

// Typical UNO shield touch wiring for MCUFRIEND-compatible ILI9341 boards.
const uint8_t YP = A3;
const uint8_t XM = A2;
const uint8_t YM = 9;
const uint8_t XP = 8;

const int16_t TS_LEFT = 120;
const int16_t TS_RT = 920;
const int16_t TS_TOP = 70;
const int16_t TS_BOT = 900;

const int16_t MINPRESSURE = 60;
const int16_t MAXPRESSURE = 1000;

const int16_t MOVE_DEADBAND = 1;
const int16_t TAP_MOVE_TOL = 8;
const uint16_t TAP_MAX_MS = 250;
}  // namespace

namespace ui {

TouchManager::TouchManager()
    : ts_(XP, YP, XM, YM, 300),
      screenW_(320),
      screenH_(240),
      lastTouched_(false),
      lastX_(0),
      lastY_(0),
      startX_(0),
      startY_(0),
        touchStartMs_(0),
        gestureMoved_(false) {}

void TouchManager::begin(int16_t screenW, int16_t screenH) {
  screenW_ = screenW;
  screenH_ = screenH;

  pinMode(XM, OUTPUT);
  pinMode(YP, OUTPUT);
}

void TouchManager::mapToScreen(const TSPoint& p, int16_t& x, int16_t& y) const {
  // Rotation=1 map (landscape) commonly requires axis swap for MCUFRIEND shields.
  x = map(p.y, TS_LEFT, TS_RT, 0, screenW_ - 1);
  y = map(p.x, TS_TOP, TS_BOT, screenH_ - 1, 0);

  if (x < 0) x = 0;
  if (x >= screenW_) x = screenW_ - 1;
  if (y < 0) y = 0;
  if (y >= screenH_) y = screenH_ - 1;
}

TouchEvent TouchManager::update() {
  TouchEvent event = {false, false, 0, 0};

  TSPoint p = ts_.getPoint();
  pinMode(XM, OUTPUT);
  pinMode(YP, OUTPUT);

  bool nowTouched = (p.z > MINPRESSURE && p.z < MAXPRESSURE);
  int16_t x = lastX_;
  int16_t y = lastY_;

  if (nowTouched) {
    mapToScreen(p, x, y);
    event.touched = true;
    event.x = x;
    event.y = y;
  }

  if (nowTouched && !lastTouched_) {
    startX_ = x;
    startY_ = y;
    touchStartMs_ = millis();
    gestureMoved_ = false;
  }

  if (nowTouched && lastTouched_) {
    int16_t dx = x - lastX_;
    int16_t dy = y - lastY_;
    int16_t totalDx = x - startX_;
    int16_t totalDy = y - startY_;

    if (abs(dx) > MOVE_DEADBAND || abs(dy) > MOVE_DEADBAND ||
        abs(totalDx) > TAP_MOVE_TOL || abs(totalDy) > TAP_MOVE_TOL) {
      gestureMoved_ = true;
    }
  }

  if (!nowTouched && lastTouched_) {
    event.x = lastX_;
    event.y = lastY_;

    int16_t totalDx = lastX_ - startX_;
    int16_t totalDy = lastY_ - startY_;
    uint32_t elapsed = millis() - touchStartMs_;

    if (!gestureMoved_ && abs(totalDx) <= TAP_MOVE_TOL && abs(totalDy) <= TAP_MOVE_TOL &&
        elapsed <= TAP_MAX_MS) {
      event.tap = true;
    }
  }

  lastTouched_ = nowTouched;
  if (nowTouched) {
    lastX_ = x;
    lastY_ = y;
  }

  return event;
}

}  // namespace ui
