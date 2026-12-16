#include "keypad.h"
#include "shared.h"

// =========================================================================
// PLACEHOLDERS FOR YOUR FUTURE LOGIC (Runs on Core 0 at 1,000 Hz)
// =========================================================================

void handleRapidTriggerAndActuation(int adcValue) {
  // TODO: Compare adcValue against sharedActuationMm & sharedRapidTrigger
  // TODO: Send USB HID Keyboard.press() / Keyboard.release() here
}

int updateKpsCounter(bool keyJustPressed) {
  // TODO: Track timestamps of keypresses over the last 1000ms
  return sharedKps; 
}

// =========================================================================
// CORE 0 FREE-RTOS TASK LOOP
// =========================================================================
void keypadTask(void *pvParameters) {
  pinMode(HALL_PIN, INPUT_PULLUP);
  analogReadResolution(12);
  analogSetPinAttenuation(HALL_PIN, ADC_11db);

  for (;;) {
    // 1. Read Hall sensor at 1,000 Hz
    int adc = analogRead(HALL_PIN);
    sharedHallAdc = adc;

    // 2. Run your keypad logic
    handleRapidTriggerAndActuation(adc);

    // 3. Yield 1ms so FreeRTOS watchdog stays happy (1,000 Hz polling)
    vTaskDelay(pdMS_TO_TICKS(1));
  }
}

void startKeypadCore0() {
  xTaskCreatePinnedToCore(
    keypadTask,   // Function to run
    "KeypadTask", // Task name
    4096,         // Stack size
    NULL,         // Parameters
    2,            // High priority
    NULL,         // Task handle
    0             // Run strictly on Core 0
  );
}
