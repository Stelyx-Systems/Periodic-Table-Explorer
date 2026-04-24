#include "screens/screen_element.h"

#include <stdio.h>

namespace {
const int16_t HEADER_H = 30;
const int16_t BTN_H = 24;
const int16_t CONTENT_Y = HEADER_H + 4;
const int16_t CONTENT_H = 182;
const int16_t BACK_X = 6;
const int16_t MORE_X = 226;
const int16_t BTN_Y = 212;
const int16_t BTN_W = 88;
}  // namespace

namespace ui {

ElementScreen::ElementScreen()
    : element_(NULL), page_(0) {}

void ElementScreen::enter(DisplayManager& display, const ElementData* element) {
  element_ = element;
  page_ = 0;
  drawStaticUi(display);
  drawElement(display);
}

ElementScreenResult ElementScreen::update(DisplayManager& display,
                                          const TouchEvent& event) {
  ElementScreenResult result = {false};

  if (!event.tap) {
    return result;
  }

  if (inBackButton(event.x, event.y)) {
    result.back = true;
    return result;
  }

  if (inMoreButton(event.x, event.y)) {
    page_ = (page_ + 1) % 2;
    drawElement(display);
    return result;
  }

  return result;
}

void ElementScreen::drawStaticUi(DisplayManager& display) {
  display.clear(color::BG);

  display.fillRect(0, 0, display.width(), HEADER_H, color::PANEL_ALT);
  display.drawFastHLine(0, HEADER_H - 1, display.width(), color::TEXT_DIM);

  display.fillRect(0, 210, display.width(), 30, color::PANEL_ALT);
  display.drawFastHLine(0, 210, display.width(), color::TEXT_DIM);

  drawFooterButtons(display);
}

bool ElementScreen::inBackButton(int16_t x, int16_t y) const {
  return (x >= BACK_X && x < (BACK_X + BTN_W) && y >= BTN_Y && y < (BTN_Y + BTN_H));
}

bool ElementScreen::inMoreButton(int16_t x, int16_t y) const {
  return (x >= MORE_X && x < (MORE_X + BTN_W) && y >= BTN_Y && y < (BTN_Y + BTN_H));
}

void ElementScreen::drawFooterButtons(DisplayManager& display) const {
  display.fillRect(BACK_X, BTN_Y, BTN_W, BTN_H, color::PANEL_ALT);
  display.drawRect(BACK_X, BTN_Y, BTN_W, BTN_H, color::TEXT_DIM);
  display.drawCenteredText(BACK_X + (BTN_W / 2), BTN_Y + 8, "BACK", color::TEXT,
                           1, color::PANEL_ALT);

  display.fillRect(MORE_X, BTN_Y, BTN_W, BTN_H, color::PANEL_ALT);
  display.drawRect(MORE_X, BTN_Y, BTN_W, BTN_H, color::TEXT_DIM);
  display.drawCenteredText(MORE_X + (BTN_W / 2), BTN_Y + 8, "MORE", color::TEXT,
                           1, color::PANEL_ALT);
}

void ElementScreen::drawRow(DisplayManager& display, int16_t y, const char* label,
                            const char* value) {
  display.drawText(8, y, label, color::TEXT_DIM, 1, color::BG);
  display.drawText(130, y, value, color::TEXT, 1, color::BG);
}

void ElementScreen::drawElement(DisplayManager& display) {
  if (element_ == NULL) {
    return;
  }

  char atomicNumber[4];

  display.fillRect(1, 1, display.width() - 2, HEADER_H - 2, color::PANEL_ALT);

  char title[30];
  snprintf(title, sizeof(title), "%u %s - %s", element_->atomicNumber,
           element_->symbol, element_->name);
  display.drawText(8, 10, title, color::TEXT, 1, color::PANEL_ALT);

  display.fillRect(0, CONTENT_Y, display.width(), CONTENT_H, color::BG);

  int16_t y = CONTENT_Y + 4;
  if (page_ == 0) {
    snprintf(atomicNumber, sizeof(atomicNumber), "%u", element_->atomicNumber);

    drawRow(display, y, "Atomic Number", atomicNumber);
    y += 16;
    drawRow(display, y, "Atomic Mass", element_->atomicMass);
    y += 16;
    drawRow(display, y, "Electron Config", element_->electronConfig);
    y += 16;
    drawRow(display, y, "Electronegativity", element_->electronegativity);
    y += 16;
    drawRow(display, y, "Oxidation States", element_->oxidationStates);
    y += 16;
    drawRow(display, y, "State", element_->stateOfMatter);
    y += 16;

    char gp[18];
    snprintf(gp, sizeof(gp), "G:%u P:%u B:%c", element_->group, element_->period,
         element_->block);
    drawRow(display, y, "Group/Period/Block", gp);

    display.drawText(132, 194, "P1/2", color::TEXT_DIM, 1, color::BG);
  } else {
    drawRow(display, y, "Density", element_->density);
    y += 16;
    drawRow(display, y, "Melting Point", element_->meltingPoint);
    y += 16;
    drawRow(display, y, "Boiling Point", element_->boilingPoint);
    y += 16;
    drawRow(display, y, "Atomic Radius", element_->atomicRadius);
    y += 16;
    drawRow(display, y, "Ionization Energy", element_->ionizationEnergy);
    y += 16;
    drawRow(display, y, "Electron Affinity", element_->electronAffinity);

    display.drawText(132, 194, "P2/2", color::TEXT_DIM, 1, color::BG);
  }
}

}  // namespace ui
