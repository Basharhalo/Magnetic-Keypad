#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();


uint16_t calData[5] = { 300, 3500, 300, 3500, 7 };


const int hallPin = 6; 

int lastSensorValue = -1;

void setup() {
  Serial.begin(115200);
  pinMode(hallPin, INPUT_PULLUP);

  tft.init();
  tft.setRotation(1);
  tft.setTouch(calData);

  tft.fillScreen(TFT_BLACK);
  
 
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.drawString("Hall Sensor Monitor", 15, 10, 4);
  
  
  tft.drawRect(15, 80, 290, 24, TFT_WHITE);
    analogReadResolution(12);
  analogSetPinAttenuation(hallPin, ADC_11db);
}

void loop() {
 
  uint16_t x = 0, y = 0;
  if (tft.getTouch(&x, &y)) {
  
    if (y > 115) {
      tft.fillCircle(x, y, 4, TFT_CYAN);
      Serial.printf("Touch -> X: %d, Y: %d\n", x, y);
    }
  }

 
  int sensorValue = analogRead(hallPin);

 
  if (abs(sensorValue - lastSensorValue) > 15) {
    lastSensorValue = sensorValue;

   
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    String valText = "Value: " + String(sensorValue) + "    ";
    tft.drawString(valText, 15, 45, 4);

  
    int maxADC = 4095; 
    int barWidth = map(sensorValue, 0, maxADC, 0, 286);
    barWidth = constrain(barWidth, 0, 286);

    
    tft.fillRect(17, 82, barWidth, 20, TFT_ORANGE);
    tft.fillRect(17 + barWidth, 82, 286 - barWidth, 20, TFT_BLACK);

    Serial.printf("Hall Value: %d\n", sensorValue);
  }

  delay(20);
}



