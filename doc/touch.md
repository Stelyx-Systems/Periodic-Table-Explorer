# Touch Module Documentation

Files:
- `src/touch/touch_manager.h`
- `src/touch/touch_manager.cpp`

## Purpose

Convert raw resistive touch reads into stable UI events.

## Wiring Assumptions

- `YP=A3`, `XM=A2`, `YM=9`, `XP=8`

## Calibration Constants

- `TS_LEFT`, `TS_RT`, `TS_TOP`, `TS_BOT`
- Pressure thresholds: `MINPRESSURE`, `MAXPRESSURE`

## Event Model

`TouchEvent` fields:
- `touched`: true while pressed
- `tap`: true on release when movement/time constraints qualify as tap
- `x`, `y`: mapped screen coordinates

Tap qualification:
- Movement under tolerance (`TAP_MOVE_TOL`)
- Duration under `TAP_MAX_MS`
- Uses start and last positions to reject drags

## Coordinate Mapping

For rotation 1 (landscape), maps:
- `x <- p.y`
- `y <- p.x` (inverted)
