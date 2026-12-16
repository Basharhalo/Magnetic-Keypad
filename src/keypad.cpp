#include "keypad.h"
#include "shared.h"


void handleRapidTriggerAndActuation(int adcValue) {
  // TODO: Compare adcValue against sharedActuationMm & sharedRapidTrigger
  // TODO: Send USB HID Keyboard.press() / Keyboard.release() here
}

int updateKpsCounter(bool keyJustPressed) {
  // TODO: Track timestamps of keypresses over the last 1000ms
  return sharedKps; 
}


void keypadTask(void *pvParameters) {
  pinMode(HALL_PIN, INPUT_PULLUP);
  analogReadResolution(12);
  analogSetPinAttenuation(HALL_PIN, ADC_11db);

  for (;;) {
    // Read Hall sensor
    int adc = analogRead(HALL_PIN);
    sharedHallAdc = adc;

    // Run keypad logic
    handleRapidTriggerAndActuation(adc);

    // Yield 1ms so FreeRTOS watchdog stays happy (1,000 Hz polling)
    vTaskDelay(pdMS_TO_TICKS(1));
  }
}

void startKeypadCore0() {
  xTaskCreatePinnedToCore(
    keypadTask,   
    "KeypadTask", 
    4096,         
    NULL,         
    2,            
    NULL,         
    0             
  );
}
