#include "data/element_store.h"

#include <SD.h>
#include <SPI.h>
#include <ctype.h>
#include <string.h>

namespace {

const uint8_t SD_CS_PINS[] = {10, 4};
const char* ELEMENT_FILE = "elements.csv";

bool g_storeInitialized = false;
bool g_sdOk = false;
ui::ElementStoreStatus g_status = ui::ELEMENT_STORE_SD_INIT_FAIL;

void trimInPlace(char* s) {
  int16_t start = 0;
  while (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n') {
    ++start;
  }

  int16_t len = strlen(s);
  int16_t end = len - 1;
  while (end >= start &&
         (s[end] == ' ' || s[end] == '\t' || s[end] == '\r' || s[end] == '\n')) {
    --end;
  }

  int16_t outLen = end - start + 1;
  if (outLen <= 0) {
    s[0] = '\0';
    return;
  }

  for (int16_t i = 0; i < outLen; ++i) {
    s[i] = s[start + i];
  }
  s[outLen] = '\0';
}

bool isNumericString(const char* s) {
  if (s[0] == '\0') {
    return false;
  }
  for (uint8_t i = 0; s[i] != '\0'; ++i) {
    if (!isdigit(s[i])) {
      return false;
    }
  }
  return true;
}

bool nextToken(char*& cursor, char* out, uint8_t outSize) {
  if (cursor == NULL || outSize == 0) {
    return false;
  }

  char* endSemi = strchr(cursor, ';');
  char* endComma = strchr(cursor, ',');
  char* end = NULL;
  if (endSemi != NULL && endComma != NULL) {
    end = (endSemi < endComma) ? endSemi : endComma;
  } else if (endSemi != NULL) {
    end = endSemi;
  } else {
    end = endComma;
  }
  uint8_t len = 0;
  if (end == NULL) {
    len = strlen(cursor);
  } else {
    len = static_cast<uint8_t>(end - cursor);
  }

  if (len >= outSize) {
    len = outSize - 1;
  }

  memcpy(out, cursor, len);
  out[len] = '\0';
  trimInPlace(out);

  if (end == NULL) {
    cursor = NULL;
  } else {
    cursor = end + 1;
  }

  return true;
}

bool parseElementLine(char* line, ui::ElementData& out) {
  char* cursor = line;
  char tok[40];

  if (!nextToken(cursor, tok, sizeof(tok))) return false;
  out.atomicNumber = static_cast<uint8_t>(atoi(tok));

  if (!nextToken(cursor, out.symbol, sizeof(out.symbol))) return false;
  if (!nextToken(cursor, out.name, sizeof(out.name))) return false;
  if (!nextToken(cursor, out.atomicMass, sizeof(out.atomicMass))) return false;
  if (!nextToken(cursor, out.electronConfig, sizeof(out.electronConfig))) return false;
  if (!nextToken(cursor, out.electronegativity, sizeof(out.electronegativity))) return false;
  if (!nextToken(cursor, out.oxidationStates, sizeof(out.oxidationStates))) return false;
  if (!nextToken(cursor, out.density, sizeof(out.density))) return false;
  if (!nextToken(cursor, out.meltingPoint, sizeof(out.meltingPoint))) return false;
  if (!nextToken(cursor, out.boilingPoint, sizeof(out.boilingPoint))) return false;
  if (!nextToken(cursor, out.atomicRadius, sizeof(out.atomicRadius))) return false;
  if (!nextToken(cursor, out.ionizationEnergy, sizeof(out.ionizationEnergy))) return false;
  if (!nextToken(cursor, out.electronAffinity, sizeof(out.electronAffinity))) return false;
  if (!nextToken(cursor, out.stateOfMatter, sizeof(out.stateOfMatter))) return false;
  if (!nextToken(cursor, tok, sizeof(tok))) return false;
  out.group = static_cast<uint8_t>(atoi(tok));
  if (!nextToken(cursor, tok, sizeof(tok))) return false;
  out.period = static_cast<uint8_t>(atoi(tok));
  if (!nextToken(cursor, tok, sizeof(tok))) return false;
  out.block = tok[0] == '\0' ? '?' : tok[0];

  return out.atomicNumber > 0;
}

uint16_t fastLineAtomicNumber(const char* line) {
  if (line == NULL || !isdigit(line[0])) {
    return 0;
  }

  uint16_t value = 0;
  for (uint8_t i = 0; line[i] != '\0' && line[i] != ';' && line[i] != ','; ++i) {
    if (!isdigit(line[i])) {
      return 0;
    }
    value = static_cast<uint16_t>(value * 10 + (line[i] - '0'));
    if (value > 999) {
      return 0;
    }
  }
  return value;
}

bool findFromSd(uint16_t atomicQuery, ui::ElementData& out) {
  if (!g_sdOk) {
    return false;
  }

  File file = SD.open(ELEMENT_FILE, FILE_READ);
  if (!file) {
    return false;
  }

  char line[260];
  uint16_t idx = 0;
  while (file.available()) {
    char c = static_cast<char>(file.read());
    if (c == '\r') {
      continue;
    }
    if (c == '\n' || idx >= sizeof(line) - 1) {
      line[idx] = '\0';
      idx = 0;

      if (line[0] == '\0' || line[0] == '#') {
        continue;
      }

      if (fastLineAtomicNumber(line) != atomicQuery) {
        continue;
      }

      if (parseElementLine(line, out) && out.atomicNumber == atomicQuery) {
        file.close();
        return true;
      }
      continue;
    }

    line[idx++] = c;
  }

  if (idx > 0) {
    line[idx] = '\0';
    if (line[0] != '\0' && line[0] != '#') {
      if (fastLineAtomicNumber(line) != atomicQuery) {
        file.close();
        return false;
      }
      if (parseElementLine(line, out) && out.atomicNumber == atomicQuery) {
        file.close();
        return true;
      }
    }
  }

  file.close();
  return false;
}

}  // namespace

namespace ui {

bool initElementStore() {
  if (g_storeInitialized && g_sdOk) {
    return g_sdOk;
  }

  g_storeInitialized = true;

  // Keep potential CS lines deselected before probing.
  for (uint8_t i = 0; i < sizeof(SD_CS_PINS); ++i) {
    pinMode(SD_CS_PINS[i], OUTPUT);
    digitalWrite(SD_CS_PINS[i], HIGH);
  }

  for (uint8_t i = 0; i < sizeof(SD_CS_PINS); ++i) {
    uint8_t cs = SD_CS_PINS[i];
    if (!SD.begin(cs)) {
      continue;
    }

    if (SD.exists(ELEMENT_FILE)) {
      g_sdOk = true;
      g_status = ui::ELEMENT_STORE_OK;
      return true;
    }

    g_status = ui::ELEMENT_STORE_FILE_MISSING;
  }

  g_sdOk = false;
  if (g_status != ui::ELEMENT_STORE_FILE_MISSING) {
    g_status = ui::ELEMENT_STORE_SD_INIT_FAIL;
  }
  return false;
}

bool findElementByQuery(const char* query, ElementData& out) {
  if (!g_sdOk && !initElementStore()) {
    return false;
  }

  char queryTrim[24];
  strncpy(queryTrim, query, sizeof(queryTrim) - 1);
  queryTrim[sizeof(queryTrim) - 1] = '\0';
  trimInPlace(queryTrim);

  if (queryTrim[0] == '\0') {
    return false;
  }

  if (!isNumericString(queryTrim)) {
    return false;
  }

  uint16_t atomicQuery = static_cast<uint16_t>(atoi(queryTrim));

  if (atomicQuery == 0 || atomicQuery > 118) {
    return false;
  }

  return findFromSd(atomicQuery, out);
}

ElementStoreStatus elementStoreStatus() { return g_status; }

}  // namespace ui
