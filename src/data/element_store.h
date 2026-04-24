#ifndef ELEMENT_STORE_H
#define ELEMENT_STORE_H

#include <Arduino.h>

namespace ui {

enum ElementStoreStatus : uint8_t {
  ELEMENT_STORE_OK = 0,
  ELEMENT_STORE_SD_INIT_FAIL,
  ELEMENT_STORE_FILE_MISSING
};

struct ElementData {
  uint8_t atomicNumber;
  char symbol[4];
  char name[20];
  char atomicMass[16];
  char electronConfig[32];
  char electronegativity[12];
  char oxidationStates[20];
  char density[20];
  char meltingPoint[16];
  char boilingPoint[16];
  char atomicRadius[12];
  char ionizationEnergy[16];
  char electronAffinity[16];
  char stateOfMatter[12];
  uint8_t group;
  uint8_t period;
  char block;
};

bool initElementStore();
bool findElementByQuery(const char* query, ElementData& out);
ElementStoreStatus elementStoreStatus();

}  // namespace ui

#endif
