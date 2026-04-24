# Data Documentation

## Source

Data file:
- `sdcard/elements.csv` in repository
- Copy to SD card root as `elements.csv`

## CSV Rules

- Header row present (ignored by parser because atomic number parse fails).
- Delimiters accepted: `;` and `,`.
- Comment lines starting with `#` are ignored.

Columns expected:
1. atomicNumber
2. symbol
3. name
4. atomicMass
5. electronConfig
6. electronegativity
7. oxidationStates
8. density
9. meltingPoint
10. boilingPoint
11. atomicRadius
12. ionizationEnergy
13. electronAffinity
14. stateOfMatter
15. group
16. period
17. block

## Query Model

- Only atomic number is supported.
- Valid range: 1 to 118.

## Store Status

`ElementStoreStatus` values:
- `ELEMENT_STORE_OK`
- `ELEMENT_STORE_SD_INIT_FAIL`
- `ELEMENT_STORE_FILE_MISSING`

## Lookup Strategy

1. Parse user input and validate numeric range.
2. Open `elements.csv` from SD.
3. Stream file line by line.
4. Fast-check first field against requested atomic number.
5. Fully parse only matching line.
