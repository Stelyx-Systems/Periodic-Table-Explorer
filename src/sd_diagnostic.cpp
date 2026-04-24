// Temporary SD diagnostic sketch
// Compile and upload this to test SD card independently
// Then revert to main.cpp in platformio.ini

#include <Arduino.h>
#include <SD.h>
#include <SPI.h>

const uint8_t CS_PINS[] = {10, 4};

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n=== SD DIAGNOSTIC ===");

  // Prepare CS lines
  for (uint8_t i = 0; i < sizeof(CS_PINS); ++i) {
    pinMode(CS_PINS[i], OUTPUT);
    digitalWrite(CS_PINS[i], HIGH);
    Serial.print("Pin ");
    Serial.print(CS_PINS[i]);
    Serial.println(" set to OUTPUT/HIGH");
  }

  delay(500);

  // Try each CS pin
  for (uint8_t i = 0; i < sizeof(CS_PINS); ++i) {
    uint8_t cs = CS_PINS[i];
    Serial.print("\nTrying CS pin ");
    Serial.println(cs);

    if (SD.begin(cs)) {
      Serial.print("  SD.begin(");
      Serial.print(cs);
      Serial.println(") SUCCESS");

      // Check for elements.csv
      if (SD.exists("elements.csv")) {
        Serial.println("  FILE FOUND: elements.csv");
        File f = SD.open("elements.csv");
        if (f) {
          Serial.print("  File size: ");
          Serial.print(f.size());
          Serial.println(" bytes");
          char buf[80];
          uint8_t n = f.readBytes(buf, sizeof(buf) - 1);
          buf[n] = '\0';
          Serial.print("  First 80 chars: ");
          Serial.println(buf);
          f.close();
        }
      } else {
        Serial.println("  FILE NOT FOUND: elements.csv");
      }

      if (SD.exists("/elements.csv")) {
        Serial.println("  FILE FOUND: /elements.csv");
      } else {
        Serial.println("  FILE NOT FOUND: /elements.csv");
      }

      Serial.println("SUCCESS - SD card ready!");
      return;
    } else {
      Serial.print("  SD.begin(");
      Serial.print(cs);
      Serial.println(") FAILED");
    }
  }

  Serial.println("\nFAILED - No SD detected on any pin");
}

void loop() {
  delay(1000);
}
