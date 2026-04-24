# UI Documentation

## Home UI

Purpose: atomic-number input and search.

Layout:
- Header title
- Input field
- Action buttons: `DEL`, `CLR`, `GO`
- 3x4 numeric keypad

Behavior:
1. Tap digits to append.
2. `DEL` removes one digit.
3. `CLR` clears input and resets status.
4. `GO` runs search.

Status messages:
- `SD OK. Enter #`
- `SD E1` (SD init failed)
- `SD E2` (file missing)
- `Invalid #`
- `Found`

Tap handling:
- Uses tap-only events from touch manager.
- Additional UI debounce (`160 ms`) prevents accidental double activation.

## Element UI

Purpose: show selected element details.

Layout:
- Header with `Z Symbol - Name`
- Content area with rows
- Footer buttons: `BACK`, `MORE`

Paging:
- Page 1/2: atomic metadata and classification
- Page 2/2: physical properties
