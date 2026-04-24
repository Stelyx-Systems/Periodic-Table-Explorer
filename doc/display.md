# Display Module Documentation

Files:
- `src/display/display_manager.h`
- `src/display/display_manager.cpp`

## Purpose

Thin abstraction over MCUFRIEND_kbv drawing primitives to keep screen code cleaner.

## Initialization

- Reads LCD ID.
- Falls back to `0x9341` for unknown IDs (`0xD3D3`, `0xFFFF`, `0x0000`).
- Sets rotation (default `1`).

## Exposed Operations

- `clear`
- `fillRect`, `drawRect`, `drawFastHLine`
- `drawText`, `drawCenteredText`
- `width`, `height`
- `raw()` for direct TFT access when needed

## Color Palette

Namespace `ui::color` defines shared constants:
- `BG`, `PANEL`, `PANEL_ALT`, `ACCENT`, `TEXT`, `TEXT_DIM`, `DANGER`
