#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Arduino.h>
#include <MCUFRIEND_kbv.h>

namespace ui {

namespace color {
static const uint16_t BG = 0x1082;       // Dark slate background
static const uint16_t PANEL = 0x18C3;    // Slightly lighter panel surface
static const uint16_t PANEL_ALT = 0x2104;
static const uint16_t ACCENT = 0x05D9;   // Cyan accent
static const uint16_t TEXT = 0xFFFF;
static const uint16_t TEXT_DIM = 0xBDF7;
static const uint16_t DANGER = 0xE145;
}  // namespace color

class DisplayManager {
 public:
  DisplayManager();

  void begin(uint8_t rotation = 1);
  void clear(uint16_t color = color::BG);

  int16_t width() const;
  int16_t height() const;

  void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
  void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
  void drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color);

  void drawText(int16_t x, int16_t y, const char* text, uint16_t color,
                uint8_t size = 1, uint16_t bg = color::BG);
  void drawCenteredText(int16_t centerX, int16_t y, const char* text,
                        uint16_t color, uint8_t size = 1,
                        uint16_t bg = color::BG);

  MCUFRIEND_kbv& raw();

 private:
  MCUFRIEND_kbv tft_;
  uint16_t lcdId_;
};

}  // namespace ui

#endif
