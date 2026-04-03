#include "sensors.h"
#include "pins.h"

#include <DHT.h>

// ============================================================
// AmpEar — Sensors Implementation
// DHT22 with rolling average for stable readings
// ============================================================

namespace Sensors {

static DHT dht(Pins::Sensor::DHT_DATA, DHT22);

static float temp_value = 0.0f;
static float hum_value  = 0.0f;
static bool  has_reading = false;

static uint32_t last_read_ms = 0;
constexpr uint32_t READ_INTERVAL_MS = 2000;  // DHT22 min interval

// Simple exponential moving average (alpha = 0.3)
constexpr float ALPHA = 0.3f;

void init() {
  dht.begin();
  Serial.println("[sensors] DHT22 initialized");
}

void update() {
  uint32_t now = millis();
  if (now - last_read_ms < READ_INTERVAL_MS) return;
  last_read_ms = now;

  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (isnan(t) || isnan(h)) {
    Serial.println("[sensors] DHT22 read failed");
    return;
  }

  if (!has_reading) {
    // First valid reading — initialize directly
    temp_value = t;
    hum_value  = h;
    has_reading = true;
  } else {
    // Smooth with EMA
    temp_value = ALPHA * t + (1.0f - ALPHA) * temp_value;
    hum_value  = ALPHA * h + (1.0f - ALPHA) * hum_value;
  }
}

float temperature() { return temp_value; }
float humidity()    { return hum_value; }
bool  is_ready()     { return has_reading; }

} // namespace sensors