#include "screens/screen_home.h"

#include <stdio.h>
#include <string.h>

#include "data/element_store.h"

namespace {
const int16_t HEADER_H = 24;
const int16_t INPUT_Y = 34;
const int16_t INPUT_H = 28;
const int16_t STATUS_Y = 66;
const int16_t ACTION_Y = 84;
const int16_t ACTION_H = 22;
const int16_t KEYBOARD_Y = 112;
const int16_t KEY_COLS = 3;
const int16_t KEY_ROWS = 4;
const int16_t KEY_W = 98;
const int16_t KEY_H = 28;
const int16_t KEY_GAP_X = 6;
const int16_t KEY_GAP_Y = 4;

const char KEYMAP[] = {'1', '2', '3', '4', '5', '6',
                       '7', '8', '9', '\0', '0', '\0'};

void setStoreErrorStatus(char* status) {
  ui::ElementStoreStatus s = ui::elementStoreStatus();
  if (s == ui::ELEMENT_STORE_SD_INIT_FAIL) {
    strcpy(status, "SD E1");
  } else if (s == ui::ELEMENT_STORE_FILE_MISSING) {
    strcpy(status, "SD E2");
  } else {
    strcpy(status, "SD ERR");
  }
}

}  // namespace

namespace ui {

HomeScreen::HomeScreen()
    : input_(),
      inputLen_(0),
      status_(),
      searchReady_(false),
      sdAvailable_(false),
      selectedElement_(),
      hasSelectedElement_(false),
      lastTapMs_(0) {
  strcpy(status_, "Enter #");
}

void HomeScreen::enter(DisplayManager& display) {
  input_[0] = '\0';
  inputLen_ = 0;
  searchReady_ = false;
  hasSelectedElement_ = false;
  sdAvailable_ = initElementStore();

  if (sdAvailable_) {
    strcpy(status_, "SD OK. Enter #");
  } else {
    setStoreErrorStatus(status_);
  }

  drawStaticUi(display);
  drawInput(display);
  drawStatus(display);
}

HomeScreenResult HomeScreen::update(DisplayManager& display,
                                    const TouchEvent& event) {
  HomeScreenResult result = {false};

  if (!event.tap) {
    return result;
  }

  uint32_t now = millis();
  if (now - lastTapMs_ < 160) {
    return result;
  }
  lastTapMs_ = now;

  if (event.y >= ACTION_Y && event.y < (ACTION_Y + ACTION_H)) {
    if (event.x >= 8 && event.x < 108) {
      backspace(display);
      return result;
    }
    if (event.x >= 112 && event.x < 212) {
      clearInput(display);
      return result;
    }
    if (event.x >= 216 && event.x < 316) {
      performSearch(display);
      if (searchReady_) {
        result.openElement = true;
      }
      return result;
    }
  }

  char key = keyAt(event.x, event.y);
  if (key != '\0') {
    appendChar(display, key);
  }

  return result;
}

void HomeScreen::drawStaticUi(DisplayManager& display) {
  display.clear(color::BG);

  display.fillRect(0, 0, display.width(), HEADER_H, color::PANEL_ALT);
  display.drawFastHLine(0, HEADER_H - 1, display.width(), color::TEXT_DIM);
  display.drawText(8, 8, "ATOMIC NUMBER SEARCH", color::TEXT, 1, color::PANEL_ALT);

  display.fillRect(8, INPUT_Y, 304, INPUT_H, color::PANEL);
  display.drawRect(8, INPUT_Y, 304, INPUT_H, color::TEXT_DIM);

  display.fillRect(8, ACTION_Y, 100, ACTION_H, color::PANEL_ALT);
  display.drawRect(8, ACTION_Y, 100, ACTION_H, color::TEXT_DIM);
  display.drawCenteredText(58, ACTION_Y + 7, "DEL", color::TEXT, 1,
                           color::PANEL_ALT);

  display.fillRect(112, ACTION_Y, 100, ACTION_H, color::PANEL_ALT);
  display.drawRect(112, ACTION_Y, 100, ACTION_H, color::TEXT_DIM);
  display.drawCenteredText(162, ACTION_Y + 7, "CLR", color::TEXT, 1,
                           color::PANEL_ALT);

  display.fillRect(216, ACTION_Y, 100, ACTION_H, color::ACCENT);
  display.drawRect(216, ACTION_Y, 100, ACTION_H, color::TEXT_DIM);
  display.drawCenteredText(266, ACTION_Y + 7, "GO", color::BG, 1,
                           color::ACCENT);

  uint8_t keyIndex = 0;
  for (int16_t r = 0; r < KEY_ROWS; ++r) {
    for (int16_t c = 0; c < KEY_COLS; ++c) {
      int16_t x = 8 + c * (KEY_W + KEY_GAP_X);
      int16_t y = KEYBOARD_Y + r * (KEY_H + KEY_GAP_Y);

      display.fillRect(x, y, KEY_W, KEY_H, color::PANEL_ALT);
      display.drawRect(x, y, KEY_W, KEY_H, color::TEXT_DIM);

      char key = KEYMAP[keyIndex++];
      if (key != '\0') {
        char label[2] = {key, '\0'};
        display.drawCenteredText(x + (KEY_W / 2), y + 10, label, color::TEXT, 1,
                                 color::PANEL_ALT);
      }
    }
  }
}

void HomeScreen::drawInput(DisplayManager& display) {
  display.fillRect(10, INPUT_Y + 2, 300, INPUT_H - 4, color::PANEL);
  display.drawText(14, INPUT_Y + 9, input_, color::TEXT, 1, color::PANEL);
}

void HomeScreen::drawStatus(DisplayManager& display) {
  display.fillRect(8, STATUS_Y, 304, 14, color::BG);
  display.drawText(8, STATUS_Y + 2, status_, color::TEXT_DIM, 1, color::BG);
}

void HomeScreen::appendChar(DisplayManager& display, char c) {
  if (inputLen_ >= sizeof(input_) - 1) {
    return;
  }

  input_[inputLen_++] = c;
  input_[inputLen_] = '\0';
  status_[0] = '\0';
  hasSelectedElement_ = false;
  searchReady_ = false;
  drawInput(display);
  drawStatus(display);
}

void HomeScreen::backspace(DisplayManager& display) {
  if (inputLen_ == 0) {
    return;
  }
  --inputLen_;
  input_[inputLen_] = '\0';
  hasSelectedElement_ = false;
  searchReady_ = false;
  drawInput(display);
}

void HomeScreen::clearInput(DisplayManager& display) {
  inputLen_ = 0;
  input_[0] = '\0';
  strcpy(status_, "Enter #");
  hasSelectedElement_ = false;
  searchReady_ = false;
  drawInput(display);
  drawStatus(display);
}

void HomeScreen::performSearch(DisplayManager& display) {
  sdAvailable_ = initElementStore();
  if (!sdAvailable_) {
    setStoreErrorStatus(status_);
    searchReady_ = false;
    drawStatus(display);
    return;
  }

  if (inputLen_ == 0) {
    strcpy(status_, "Invalid #");
    hasSelectedElement_ = false;
    searchReady_ = false;
    drawStatus(display);
    return;
  }

  if (findElementByQuery(input_, selectedElement_)) {
    strcpy(status_, "Found");
    hasSelectedElement_ = true;
    searchReady_ = true;
  } else {
    strcpy(status_, "Invalid #");
    hasSelectedElement_ = false;
    searchReady_ = false;
  }

  drawStatus(display);
}

const ElementData* HomeScreen::selectedElement() const {
  if (!hasSelectedElement_) {
    return NULL;
  }
  return &selectedElement_;
}

char HomeScreen::keyAt(int16_t x, int16_t y) const {
  int16_t maxX = 8 + (KEY_COLS * KEY_W) + ((KEY_COLS - 1) * KEY_GAP_X);
  int16_t maxY = KEYBOARD_Y + (KEY_ROWS * KEY_H) + ((KEY_ROWS - 1) * KEY_GAP_Y);
  if (x < 8 || x >= maxX || y < KEYBOARD_Y || y >= maxY) {
    return '\0';
  }

  int16_t relX = x - 8;
  int16_t relY = y - KEYBOARD_Y;

  int16_t col = relX / (KEY_W + KEY_GAP_X);
  int16_t row = relY / (KEY_H + KEY_GAP_Y);

  int16_t inCellX = relX % (KEY_W + KEY_GAP_X);
  int16_t inCellY = relY % (KEY_H + KEY_GAP_Y);

  if (col < 0 || col >= KEY_COLS || row < 0 || row >= KEY_ROWS ||
      inCellX >= KEY_W || inCellY >= KEY_H) {
    return '\0';
  }

  int16_t idx = row * KEY_COLS + col;
  if (idx < 0 || idx >= static_cast<int16_t>(sizeof(KEYMAP))) {
    return '\0';
  }

  char key = KEYMAP[idx];
  return key;
}

}  // namespace ui
