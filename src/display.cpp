#include "display.h"
#include "theme.h"
#include "pins.h"

#include <TFT_eSPI.h>

// ============================================================
// AmpEar — Display Implementation
// Uses full-screen sprite in PSRAM for flicker-free rendering
// ============================================================

namespace Display {

static TFT_eSPI tft;
static TFT_eSprite canvas(&tft);  // double buffer in PSRAM

// ── Animation state ─────────────────────────────────────────
static uint32_t frame_count = 0;
static uint32_t last_draw_ms = 0;
constexpr uint32_t FRAME_INTERVAL_MS = 50;  // ~20fps

// ── Internal helpers ────────────────────────────────────────

/// Blend two RGB565 colors by ratio (0-255, 0=color_a, 255=color_b)
static uint16_t blend(uint16_t a, uint16_t b, uint8_t ratio) {
  uint8_t r_a = (a >> 11) & 0x1F, g_a = (a >> 5) & 0x3F, b_a = a & 0x1F;
  uint8_t r_b = (b >> 11) & 0x1F, g_b = (b >> 5) & 0x3F, b_b = b & 0x1F;

  uint8_t r = r_a + ((r_b - r_a) * ratio >> 8);
  uint8_t g = g_a + ((g_b - g_a) * ratio >> 8);
  uint8_t bl = b_a + ((b_b - b_a) * ratio >> 8);

  return (r << 11) | (g << 5) | bl;
}

/// Draw a rounded rectangle on the sprite
static void draw_round_rect(int x, int y, int w, int h, int r, uint16_t color) {
  canvas.drawRoundRect(x, y, w, h, r, color);
}

/// Fill a rounded rectangle on the sprite
static void fill_round_rect(int x, int y, int w, int h, int r, uint16_t color) {
  canvas.fillRoundRect(x, y, w, h, r, color);
}

/// Draw ambient gradient background with slow color cycling
static void draw_background() {
  // Slow hue shift based on time
  float phase = frame_count * 0.02f;
  uint8_t shift = (uint8_t)(127.5f * (1.0f + sinf(phase)));

  uint16_t top_color = blend(Theme::BG_PRIMARY, Theme::rgb(8, 12, 32), shift);
  uint16_t bot_color = blend(Theme::BG_PRIMARY, Theme::rgb(16, 8, 24), 255 - shift);

  // Simple vertical gradient (banded, not per-pixel for speed)
  constexpr int BANDS = 16;
  int band_h = Theme::SCREEN_H / BANDS;

  for (int i = 0; i < BANDS; i++) {
    uint8_t ratio = (i * 255) / BANDS;
    uint16_t color = blend(top_color, bot_color, ratio);
    canvas.fillRect(0, i * band_h, Theme::SCREEN_W, band_h, color);
  }
}

/// Draw the AmpEar logo / title area
static void draw_header(bool bt_connected) {
  canvas.setTextDatum(TC_DATUM);  // top-center

  // Title
  canvas.setTextColor(Theme::BLUE);
  canvas.setTextSize(2);
  canvas.drawString("AmpEar", Theme::SCREEN_W / 2, 16);

  // BT status pill
  uint16_t pill_color = bt_connected ? Theme::GREEN : Theme::TEXT_MUTED;
  const char* pill_text = bt_connected ? "BT Connected" : "BT Waiting...";

  int pill_w = 120;
  int pill_h = 20;
  int pill_x = (Theme::SCREEN_W - pill_w) / 2;
  int pill_y = 44;

  fill_round_rect(pill_x, pill_y, pill_w, pill_h, 10, pill_color);
  canvas.setTextColor(Theme::BG_PRIMARY);
  canvas.setTextSize(1);
  canvas.drawString(pill_text, Theme::SCREEN_W / 2, pill_y + 6);
}

/// Draw temperature and humidity card
static void draw_sensor_card(float temperature, float humidity) {
  int card_x = Theme::PADDING;
  int card_y = 76;
  int card_w = Theme::SCREEN_W - 2 * Theme::PADDING;
  int card_h = 80;

  fill_round_rect(card_x, card_y, card_w, card_h, Theme::RADIUS, Theme::BG_SURFACE);
  draw_round_rect(card_x, card_y, card_w, card_h, Theme::RADIUS, Theme::BG_ELEVATED);

  // Temperature — large display
  canvas.setTextDatum(TL_DATUM);
  canvas.setTextColor(Theme::TEXT_PRIMARY);
  canvas.setTextSize(3);

  char temp_str[10];
  snprintf(temp_str, sizeof(temp_str), "%.1f", temperature);
  canvas.drawString(temp_str, card_x + 16, card_y + 14);

  // Degree symbol and C
  canvas.setTextSize(2);
  canvas.setTextColor(Theme::TEXT_DIM);

  int temp_text_w = canvas.textWidth(temp_str) * 3 / 2;  // approximate
  canvas.drawString("C", card_x + 16 + temp_text_w + 8, card_y + 18);

  // Small circle for degree sign
  canvas.drawCircle(card_x + 16 + temp_text_w + 2, card_y + 18, 3, Theme::TEXT_DIM);

  // Humidity — right side
  canvas.setTextDatum(TR_DATUM);
  canvas.setTextColor(Theme::CYAN);
  canvas.setTextSize(2);

  char hum_str[12];
  snprintf(hum_str, sizeof(hum_str), "%.0f%%", humidity);
  canvas.drawString(hum_str, card_x + card_w - 16, card_y + 14);

  // Label
  canvas.setTextSize(1);
  canvas.setTextColor(Theme::TEXT_MUTED);
  canvas.drawString("humidity", card_x + card_w - 16, card_y + 38);

  // Divider
  int div_x = card_x + card_w - 80;
  canvas.drawFastVLine(div_x, card_y + 12, card_h - 24, Theme::BG_ELEVATED);
}

/// Draw ambient visualizer — floating orbs that drift slowly
static void draw_ambient_orbs() {
  int base_y = 180;

  for (int i = 0; i < 5; i++) {
    float phase = frame_count * 0.015f + i * 1.3f;
    int x = (int)(Theme::SCREEN_W / 2 + 80 * sinf(phase + i));
    int y = (int)(base_y + 50 + 40 * cosf(phase * 0.7f + i * 0.9f));
    int r = 12 + (int)(6 * sinf(phase * 0.5f));

    // Pick color per orb
    uint16_t colors[] = {Theme::BLUE, Theme::PURPLE, Theme::CYAN, Theme::GREEN, Theme::AMBER};
    uint16_t color = colors[i % 5];

    // Draw soft glow (concentric circles with decreasing opacity)
    for (int ring = r + 8; ring > r; ring -= 2) {
      uint16_t glow = blend(Theme::BG_PRIMARY, color, 40);
      canvas.drawCircle(x, y, ring, glow);
    }
    canvas.fillCircle(x, y, r, color);
  }
}

/// Draw bottom status bar
static void draw_status_bar() {
  int bar_y = Theme::SCREEN_H - 28;

  canvas.setTextDatum(BL_DATUM);
  canvas.setTextColor(Theme::TEXT_MUTED);
  canvas.setTextSize(1);
  canvas.drawString("AmpEar v0.1", Theme::PADDING, bar_y + 16);

  canvas.setTextDatum(BR_DATUM);

  char fps_str[10];
  snprintf(fps_str, sizeof(fps_str), "%dfps", 1000 / FRAME_INTERVAL_MS);
  canvas.drawString(fps_str, Theme::SCREEN_W - Theme::PADDING, bar_y + 16);
}

// ── Public API ──────────────────────────────────────────────

void init() {
  tft.init();
  tft.setRotation(0);  // portrait, USB port at bottom
  tft.fillScreen(Theme::BG_PRIMARY);

  // Create sprite in PSRAM — full screen double buffer
  canvas.setColorDepth(16);
  canvas.createSprite(Theme::SCREEN_W, Theme::SCREEN_H);
  canvas.setSwapBytes(true);

  Serial.printf("[display] TFT initialized %dx%d\n", Theme::SCREEN_W, Theme::SCREEN_H);
  Serial.printf("[display] Sprite buffer: %d bytes (PSRAM)\n",
                Theme::SCREEN_W * Theme::SCREEN_H * 2);
}

void splash() {
  canvas.fillSprite(Theme::BG_PRIMARY);

  canvas.setTextDatum(MC_DATUM);
  canvas.setTextColor(Theme::BLUE);
  canvas.setTextSize(3);
  canvas.drawString("AmpEar", Theme::SCREEN_W / 2, Theme::SCREEN_H / 2 - 20);

  canvas.setTextColor(Theme::TEXT_MUTED);
  canvas.setTextSize(1);
  canvas.drawString("DIY Bluetooth Speaker", Theme::SCREEN_W / 2, Theme::SCREEN_H / 2 + 16);

  // Decorative line
  int line_y = Theme::SCREEN_H / 2 + 36;
  int line_w = 80;
  int line_x = (Theme::SCREEN_W - line_w) / 2;
  for (int i = 0; i < line_w; i++) {
    uint8_t ratio = (i * 255) / line_w;
    uint16_t color = blend(Theme::BLUE, Theme::PURPLE, ratio);
    canvas.drawPixel(line_x + i, line_y, color);
    canvas.drawPixel(line_x + i, line_y + 1, color);
  }

  canvas.pushSprite(0, 0);
}

void update(float temperature, float humidity, bool bt_connected) {
  uint32_t now = millis();
  if (now - last_draw_ms < FRAME_INTERVAL_MS) return;
  last_draw_ms = now;

  // Draw everything to sprite (off-screen buffer)
  draw_background();
  draw_header(bt_connected);
  draw_sensor_card(temperature, humidity);
  draw_ambient_orbs();
  draw_status_bar();

  // Push entire sprite to screen in one go — no flicker
  canvas.pushSprite(0, 0);
  frame_count++;
}

void set_brightness(uint8_t level) {
  // Only works if TFT backlight (BL) pin is wired to a GPIO
  // Most ILI9341 modules have BL tied to VCC (always on)
  // If you wire BL to a GPIO, uncomment:
  // analogWrite(BL_PIN, level);
  (void)level;
}

} // namespace Display