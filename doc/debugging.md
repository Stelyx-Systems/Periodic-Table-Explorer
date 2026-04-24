# Debugging Guide

## Serial Trace Markers

Current runtime prints:
- `BOOT`: system initialized
- `GO`: GO button accepted
- `OPEN`: valid element selected and transition requested
- `MISS`: GO path had no selected element

Use monitor at 115200 baud.

## SD Troubleshooting

If home status is:
- `SD E1`: SD init failed
- `SD E2`: `elements.csv` missing from card root

Checklist:
1. Card formatted FAT16/FAT32.
2. File name exactly `elements.csv`.
3. File is in SD root, not subfolder.
4. Try both shield-compatible CS lines (handled automatically by code).

## Use SD Diagnostic Firmware

Upload `uno_sd_diag` to isolate SD issues from UI code.

It reports:
- SD.begin result for CS pin 10 and 4
- Whether `elements.csv` exists
- First bytes of file if found

## Common Runtime Issues

### All numbers invalid
- Often caused by CSV delimiter mismatch.
- Parser now accepts both semicolon and comma separators.

### Freeze on valid GO
- Usually memory pressure or deep parse path issues.
- Current implementation avoids duplicate element copies and minimizes parser stack usage.

### Upload fails with access denied
- Serial monitor still owns COM port.
- Close monitor and retry upload.
