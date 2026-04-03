#pragma once

#include <cstdint>

// ============================================================
// AmpEar — UI Theme
// Color palette and layout constants for ILI9341 240x320
// ============================================================

// TFT_eSPI uses 16-bit RGB565 color format
// Convert 24-bit hex to RGB565: ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)

namespace Theme {

// ── Base Colors (dark theme, inspired by the viz we built) ──
constexpr uint16_t BG_PRIMARY   = 0x0841;  // #0a1018 — deep dark blue-black
constexpr uint16_t BG_SURFACE   = 0x10A2;  // #111a22 — card surface
constexpr uint16_t BG_ELEVATED  = 0x18E3;  // #1a1e28 — raised elements

// ── Text ────────────────────────────────────────────────────
constexpr uint16_t TEXT_PRIMARY = 0xE73C;   // #e6edf3 — bright white
constexpr uint16_t TEXT_DIM     = 0x8C71;   // #8b949e — secondary
constexpr uint16_t TEXT_MUTED   = 0x6B6D;   // #6e7681 — subtle

// ── Accent Colors ───────────────────────────────────────────
constexpr uint16_t BLUE         = 0x5CDF;   // #58a6ff
constexpr uint16_t GREEN        = 0x3E6A;   // #3fb950
constexpr uint16_t AMBER        = 0xED86;   // #e3b341
constexpr uint16_t PURPLE       = 0xA37F;   // #a371f7
constexpr uint16_t CYAN         = 0x569B;   // #56d4dd
constexpr uint16_t RED          = 0xFA09;   // #f85149

// ── Layout ──────────────────────────────────────────────────
constexpr int SCREEN_W = 240;
constexpr int SCREEN_H = 320;
constexpr int PADDING  = 12;
constexpr int RADIUS   = 8;

// ── Helper: convert 8-bit RGB to RGB565 at compile time ─────
constexpr uint16_t rgb(uint8_t r, uint8_t g, uint8_t b) {
  return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}

} // namespace Theme
