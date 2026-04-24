# Periodic Table Touch UI (Arduino UNO + MCUFRIEND)

A modular periodic-table element lookup app for Arduino UNO with:
- MCUFRIEND_kbv TFT display
- Adafruit TouchScreen resistive touch
- SD-card-backed element dataset
- Numeric keypad search by atomic number

## Features

- Search by atomic number from on-screen keypad
- SD card data source (`elements.csv`) with parser support for both `;` and `,` delimiters
- Element detail screen with two pages (`MORE`)
- Back navigation to home (`BACK`)
- Touch tap filtering for better resistive usability
- Built-in serial trace markers for transition debugging (`BOOT`, `GO`, `OPEN`, `MISS`)

## Hardware

- Arduino UNO
- 2.4 inch MCUFRIEND-compatible TFT shield (ILI9341-class)
- Resistive touch panel on shield
- microSD card with `elements.csv` in card root

## Quick Start

1. Put `elements.csv` in SD root.
2. Build and upload main app:

```powershell
& "$env:USERPROFILE\.platformio\penv\Scripts\platformio.exe" run -e uno --target upload --upload-port COM7
```

3. Use keypad to enter atomic number and press `GO`.

## Documentation Map

- [Documentation index](doc/README.md)
- [System architecture](doc/system.md)
- [UI documentation](doc/ui.md)
- [Screens and navigation](doc/screens.md)
- [Data and SD format](doc/data.md)
- [Display module](doc/display.md)
- [Touch module](doc/touch.md)
- [Build and deploy](doc/build-and-deploy.md)
- [Debugging guide](doc/debugging.md)

## Project Structure

```text
platformio.ini
sdcard/
  elements.csv
src/
  main.cpp
  ui/
  screens/
  data/
  display/
  touch/
  components/
  sd_diagnostic.cpp
doc/
  *.md
```

## Notes

- UNO memory is tight; avoid large temporary allocations.
- If SD is not loading, run SD diagnostic environment (`uno_sd_diag`) described in [debugging guide](doc/debugging.md).
