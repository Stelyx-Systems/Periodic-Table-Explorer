# System Documentation

## Overview

The application is a touch-driven finite-state UI running on Arduino UNO.

Runtime flow:
1. `main.cpp` creates `UiManager`.
2. `UiManager::begin()` initializes serial, display, touch, and home screen.
3. `UiManager::update()` processes touch events and routes to active screen.

## State Machine

States:
- `HOME_SCREEN`
- `ELEMENT_SCREEN`

Transitions:
1. `HOME_SCREEN` -> `ELEMENT_SCREEN` when search succeeds and selected element is available.
2. `ELEMENT_SCREEN` -> `HOME_SCREEN` when `BACK` is tapped.

## Module Responsibilities

- `src/ui`: state machine and orchestration.
- `src/screens`: screen-level rendering and user actions.
- `src/data`: SD-card init, CSV parsing, query lookup.
- `src/display`: wrapper around TFT drawing primitives.
- `src/touch`: raw touch sampling and tap recognition.
- `src/components`: small reusable UI primitives.

## Boot Sequence

1. Serial starts at 115200.
2. Display initializes with rotation 1.
3. Touch manager receives current display width/height.
4. Home screen loads SD status and draws keypad UI.

## Performance and Memory

Design constraints for UNO:
- Keep stack usage low in search and rendering paths.
- Avoid dynamic allocation.
- Minimize full-screen redraws.

Current strategy:
- Parse only matching lines after fast atomic number pre-check.
- Store selected element once in `HomeScreen` and pass pointer to detail screen.
