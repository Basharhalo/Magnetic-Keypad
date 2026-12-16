#include <Arduino.h>
#include "shared.h"
#include "keypad.h"
#include "ui.h"

// Define the actual memory for the shared variables declared in shared.h
std::atomic<int> sharedHallAdc{0};
std::atomic<float> sharedActuationMm{1.5f};
std::atomic<bool> sharedRapidTrigger{true};
std::atomic<int> sharedKps{0};

void setup() {
  Serial.begin(115200);

  // initialize Screen & UI on Core 1
  initUI();

  // Launch Keypad on Core 0
  startKeypadCore0();
}

void loop() {
  // Runs on Core 1 at 60 FPS
  updateUI();
  delay(15);
}

