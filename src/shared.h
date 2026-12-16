#pragma once
#include <Arduino.h>
#include <atomic>

// Hardware Pins
const int HALL_PIN = 6;

// Shared state between Core 0 (Keypad) and Core 1 (UI)
extern std::atomic<int> sharedHallAdc;
extern std::atomic<float> sharedActuationMm;
extern std::atomic<bool> sharedRapidTrigger;
extern std::atomic<int> sharedKps;
