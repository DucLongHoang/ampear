#pragma once

// ============================================================
// AmpEar — Sensors Module
// DHT22 temperature and humidity with averaging
// ============================================================

namespace Sensors {

/// Initialize the DHT22 sensor
void init();

/// Read sensor values. Call periodically (every 2s is fine, DHT22 is slow)
/// Values are smoothed with a rolling average
void update();

/// Get latest temperature in Celsius
float temperature();

/// Get latest relative humidity in percent
float humidity();

/// Returns true if sensor has valid readings
bool is_ready();

} // namespace sensors