# SAR WiFi/BLE/GPS scanner for TTGO T-Beam AXP2101 v1.2

Szkic dla **TTGO T-Beam AXP2101 v1.2** (ESP32), który:

- cyklicznie skanuje sieci Wi‑Fi (w trybie stacji, bez łączenia),
- skanuje urządzenia BLE z użyciem NimBLE (lżejsza biblioteka),
- odczytuje dane z modułu GNSS (Ublox M6/M8) i drukuje je na **Serial**.

Nie wymaga OLED-a – wszystkie logi lecą na port szeregowy.

## Pinout użyty w szkicu

| Funkcja | Pin ESP32 |
| --- | --- |
| GNSS RX (z modułu) | `34` |
| GNSS TX (do modułu) | `12` |
| I2C (PMU/OLED) | `21` (SDA), `22` (SCL) |

Pozostałe piny LoRa pozostają niewykorzystane w tym szkicu.

## Wymagania

- PlatformIO lub Arduino IDE (2.x). Kod pisany pod framework Arduino.
- Biblioteki: `TinyGPSPlus`, `NimBLE-Arduino` (w PlatformIO dodane w `platformio.ini`).
- Prędkość portu szeregowego: **115200**.

## Szybki start (PlatformIO)

1. Zainstaluj PlatformIO (CLI lub w VS Code).
2. Podłącz T-Beam w trybie programowania (USB-C), wybierz port.
3. W katalogu projektu uruchom:

   ```bash
   pio run --target upload
   pio device monitor
   ```

## Co wypisuje na Serial

- Po starcie pokazuje konfigurację pinów GPS.
- Co `WIFI_SCAN_INTERVAL_MS` (domyślnie 15 s) wykonuje pełny cykl:
  - bieżący status GPS (jeśli jest fix, to lat/lon/HDOP/wysokość/liczba satelitów),
  - listę sieci Wi‑Fi z RSSI, kanałem, BSSID i typem szyfrowania,
  - listę urządzeń BLE z nazwą (jeśli jest), RSSI, adresem i typem reklamy.

## Dostosowanie

- Zmiana pinów GPS lub interwałów skanowania: edytuj `platformio.ini` (`GPS_RX_PIN`, `GPS_TX_PIN`, `WIFI_SCAN_INTERVAL_MS`, `BLE_SCAN_DURATION_S`).
- Jeśli używasz Arduino IDE, ustaw te same makra w szkicu (przed `setup()`),
  albo dopisz `#define` w górnej części `src/main.cpp`.

## Uwagi terenowe

- GNSS potrzebuje widoku nieba; wewnątrz budynków fix może nie być dostępny.
- Podczas skanowania Wi‑Fi radio 2.4 GHz jest zajęte – jeśli jednocześnie używasz LoRa,
  możesz wydłużyć interwał skanowania, by ograniczyć zakłócenia i pobór mocy.
