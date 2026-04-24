# Screens Documentation

## Home Screen (`screen_home`)

Public API:
- `enter(DisplayManager&)`
- `update(DisplayManager&, const TouchEvent&)`
- `selectedElement() const`

Internal responsibilities:
- Draw static keypad and action controls
- Maintain input buffer and status text
- Perform search via `findElementByQuery`
- Cache matched `ElementData` for state transition

## Element Screen (`screen_element`)

Public API:
- `enter(DisplayManager&, const ElementData*)`
- `update(DisplayManager&, const TouchEvent&)`

Internal responsibilities:
- Render two pages from one `ElementData` object
- Handle `BACK` and `MORE`

## Navigation Contract

- Home screen returns `openElement=true` only when a valid element is already cached.
- UI manager reads `selectedElement()` and transitions without running a duplicate lookup.
