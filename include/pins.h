#pragma once

// ============================================================
// AmpEar — Pin Definitions
// ESP32-S3 N16R8 GPIO assignments
// ============================================================

// ── TFT Display (ILI9341 2.4" / 2.8" SPI) ─────────────────
// These must match the -D flags in platformio.ini build_flags
// They're duplicated here for code readability only
namespace Pins {

namespace Tft {
  constexpr int MOSI = 11;
  constexpr int SCLK = 12;
  constexpr int CS   = 10;
  constexpr int DC   = 9;
  constexpr int RST  = 8;
}

// ── DHT22 Temperature & Humidity Sensor ─────────────────────
namespace Sensor {
  constexpr int DHT_DATA = 4;
}

// ── MAX98357A I2S Amplifier ─────────────────────────────────
namespace Audio {
  constexpr int I2S_BCLK = 5;
  constexpr int I2S_LRC  = 6;
  constexpr int I2S_DIN  = 7;
}

// ── Onboard RGB LED (WS2812) ────────────────────────────────
namespace Led {
  constexpr int RGB = 48;  // common on ESP32-S3 DevKitC-1
}

} // namespace Pins
