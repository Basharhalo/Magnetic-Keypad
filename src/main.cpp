#include <Arduino.h>
#include "shared.h"
#include "keypad.h"
#include "ui.h"

// Define the actual memory for the shared variables declared in shared.h
volatile int sharedHallAdc = 0;
volatile float sharedActuationMm = 1.5;
volatile bool sharedRapidTrigger = true;
volatile int sharedKps = 0;

void setup() {
  Serial.begin(115200);

  // nitialize Screen & UI on Core 1
  initUI();

  // Launch Keypad on Core 0
  startKeypadCore0();
}

void loop() {
  // Runs on Core 1 at 60 FPS
  updateUI();
  delay(15);
}

