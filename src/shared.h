#pragma once
#include <Arduino.h>

// Hardware Pins
const int HALL_PIN = 6;

// Shared state between Core 0 (Keypad) and Core 1 (UI)
extern volatile int sharedHallAdc;
extern volatile float sharedActuationMm;
extern volatile bool sharedRapidTrigger;
extern volatile int sharedKps;
