#include <Arduino.h>

#include "display.h"
#include "sensors.h"
#include "pins.h"

// ============================================================
// AmpEar — Main
// DIY Bluetooth Speaker with ambient display
// ============================================================

void setup() {
  Serial.begin(115200);
  delay(1000);


  Serial.println();
  Serial.println("=============================");
  Serial.println("  AmpEar v0.1");
  Serial.println("  ESP32-S3 N16R8");
  Serial.println("=============================");
  Serial.println();

  // Initialize display first — gives visual feedback
  Display::init();
  Display::splash();
  delay(2000);

  // Initialize sensors
  Sensors::init();

  Serial.println("[main] Setup complete");
}

void loop() {
  // Update sensor readings (internally rate-limited to 2s)
  Sensors::update();

  // Update display (~20fps, internally rate-limited)
  Display::update(
    Sensors::temperature(),
    Sensors::humidity(),
    false  // TODO: replace with actual BT connection state
  );
}