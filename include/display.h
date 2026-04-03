#pragma once

#include <cstdint>

// ============================================================
// AmpEar — Display Module
// TFT ILI9341 rendering with sprite double-buffering
// ============================================================

namespace Display {

/// Initialize TFT and sprite buffer (uses PSRAM)
void init();

/// Draw the ambient screen (call in loop)
/// Shows temperature, time-based color shifts, and audio state
void update(float temperature, float humidity, bool bt_connected);

/// Show a startup splash screen
void splash();

/// Set screen brightness (0-255) via PWM on backlight pin if wired
void set_brightness(uint8_t level);

} // namespace Display