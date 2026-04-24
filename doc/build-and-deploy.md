# Build and Deploy

## PlatformIO Environments

Defined in `platformio.ini`:
- `uno`: main app
- `uno_sd_diag`: SD diagnostic sketch (`src/sd_diagnostic.cpp`)

## Build Commands

Main app:

```powershell
& "$env:USERPROFILE\.platformio\penv\Scripts\platformio.exe" run -e uno
```

Diagnostic:

```powershell
& "$env:USERPROFILE\.platformio\penv\Scripts\platformio.exe" run -e uno_sd_diag
```

## Upload Commands

Main app:

```powershell
& "$env:USERPROFILE\.platformio\penv\Scripts\platformio.exe" run -e uno --target upload --upload-port COM7
```

Diagnostic:

```powershell
& "$env:USERPROFILE\.platformio\penv\Scripts\platformio.exe" run -e uno_sd_diag --target upload --upload-port COM7
```

## Serial Monitor

```powershell
& "$env:USERPROFILE\.platformio\penv\Scripts\platformio.exe" device monitor -p COM7 -b 115200
```

Note: close serial monitor before upload, otherwise COM port access fails.
