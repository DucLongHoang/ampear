# AmpEar — Wiring Reference

## TFT ILI9341 (2.4" or 2.8") → ESP32-S3

| TFT Pin | ESP32 GPIO | Wire Color (suggestion)    |
| ------- | ---------- | -------------------------- |
| VCC     | 3.3V       | Red                        |
| GND     | GND        | Black                      |
| CS      | GPIO 10    | Orange                     |
| RST     | GPIO 8     | White                      |
| DC      | GPIO 9     | Yellow                     |
| MOSI    | GPIO 11    | Blue                       |
| SCK     | GPIO 12    | Green                      |
| LED     | 3.3V       | Red (backlight, always on) |

Touch pins (optional, not used yet):
| T_CLK | - | not connected |
| T_CS | - | not connected |
| T_DIN | - | not connected |
| T_DO | - | not connected |

## DHT22 (when you wire it next)

| DHT22 Wire    | ESP32 GPIO |
| ------------- | ---------- |
| Red (VCC)     | 3.3V       |
| Black (GND)   | GND        |
| Yellow (DATA) | GPIO 4     |

## MAX98357A (when you wire it next)

| Amp Pin | ESP32 GPIO                                      |
| ------- | ----------------------------------------------- |
| VIN     | 5V (VBUS)                                       |
| GND     | GND                                             |
| BCLK    | GPIO 5                                          |
| LRC     | GPIO 6                                          |
| DIN     | GPIO 7                                          |
| SD      | not connected (pulls high internally = L+R mix) |

## Notes

- All connections use female-to-female jumper wires
- TFT and DHT22 run on 3.3V
- MAX98357A runs on 5V (from USB VBUS pin)
- GPIO 35-42 are reserved for PSRAM on N16R8 — never use them
