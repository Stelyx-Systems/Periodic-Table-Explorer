#include "display/display_manager.h"

namespace ui {

DisplayManager::DisplayManager() : tft_(), lcdId_(0) {}

void DisplayManager::begin(uint8_t rotation) {
  lcdId_ = tft_.readID();
  if (lcdId_ == 0xD3D3 || lcdId_ == 0xFFFF || lcdId_ == 0x0000) {
    lcdId_ = 0x9341;
  }

  tft_.begin(lcdId_);
  tft_.setRotation(rotation);
  clear();
}

void DisplayManager::clear(uint16_t color) { tft_.fillScreen(color); }

int16_t DisplayManager::width() const { return tft_.width(); }

int16_t DisplayManager::height() const { return tft_.height(); }

void DisplayManager::fillRect(int16_t x, int16_t y, int16_t w, int16_t h,
                              uint16_t color) {
  tft_.fillRect(x, y, w, h, color);
}

void DisplayManager::drawRect(int16_t x, int16_t y, int16_t w, int16_t h,
                              uint16_t color) {
  tft_.drawRect(x, y, w, h, color);
}

void DisplayManager::drawFastHLine(int16_t x, int16_t y, int16_t w,
                                   uint16_t color) {
  tft_.drawFastHLine(x, y, w, color);
}

void DisplayManager::drawText(int16_t x, int16_t y, const char* text,
                              uint16_t color, uint8_t size, uint16_t bg) {
  tft_.setCursor(x, y);
  tft_.setTextColor(color, bg);
  tft_.setTextSize(size);
  tft_.print(text);
}

void DisplayManager::drawCenteredText(int16_t centerX, int16_t y,
                                      const char* text, uint16_t color,
                                      uint8_t size, uint16_t bg) {
  uint16_t len = strlen(text);
  int16_t w = static_cast<int16_t>(len) * 6 * size;
  int16_t x = centerX - (w / 2);
  drawText(x, y, text, color, size, bg);
}

MCUFRIEND_kbv& DisplayManager::raw() { return tft_; }

}  // namespace ui
