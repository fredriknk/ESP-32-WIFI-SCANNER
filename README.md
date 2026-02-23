# ESP32 WiFi Scanner + Interactive Connect

Simple ESP32 (Arduino + PlatformIO) firmware that:
- Scans nearby Wi-Fi access points
- Prints SSID, RSSI, channel, and security status
- Lets you press Enter to select an AP
- Prompts for password (if needed)
- Attempts connection and reports success/failure
- Checks basic internet reachability

## Board / Environment

Configured in `platformio.ini`:
- `env:esp32-c3-devkitc-02`
- `framework = arduino`
- `monitor_speed = 115200`

## Build and Flash

From this project folder:

```bash
pio run
pio run -t upload
pio device monitor -b 115200
```

## Serial Monitor Settings

Set line ending to:
- `Newline`, or
- `Both NL & CR`

The interactive prompts rely on Enter sending a newline.

## How to Use

1. Open serial monitor at `115200`.
2. Wait for scan results.
3. Press `Enter` to start connect flow.
4. Enter AP number (for example `1`) and press Enter.
5. If AP is secured, enter password and press Enter.
6. Device reports:
   - Wi-Fi connection status
   - IP address (if connected)
   - `Internet check: OK` or `FAILED`
7. Device disconnects and returns to scan mode.

## Notes

- RSSI is in dBm (closer to 0 is stronger, e.g. `-45` is stronger than `-80`).
- Open networks do not require a password prompt.
- Internet check uses a simple HTTP HEAD request to `example.com`.
