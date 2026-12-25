#include <stdio.h>
#include "ui.h"
#include "shared.h"
#include <SPI.h>
#include <TFT_eSPI.h>
#include "bg1.h"
#include "bg2.h"
#include "bg3.h"
#include "bg4.h"
#include "bg5.h"
#include "bg6.h"
#include "bg7.h"
#include "bg8.h"

TFT_eSPI tft = TFT_eSPI();

const uint16_t *backgrounds[] = {bg1, bg2, bg3, bg4, bg5, bg6, bg7, bg8};
const int totalBackgrounds = sizeof(backgrounds) / sizeof(backgrounds[0]);
int currentBg = 0;

uint16_t calData[5] = {300, 3500, 300, 3500, 4};

int lastSensorValue = -1;
int lastKpsValue = -1;
unsigned long lastTouchTime = 0;

void updateRapidTriggerIndicator()
{
  uint16_t btnColor = sharedRapidTrigger ? 0xC780 : 0x4208;
  tft.fillEllipse(120, 89, 20, 18, btnColor);
}

void updateActuationUI()
{
  if (sharedRapidTrigger)
  {
    tft.setTextSize(1);
    tft.setTextColor(0xFFFF, 0x0000);
    char buf[32];
    snprintf(buf, sizeof(buf), " Actuation Point: %.1fmm ", sharedActuationMm.load());
    tft.drawString(buf, 52, 203, 1);

    int fillW = map((int)(sharedActuationMm.load() * 10.0f + 0.5f), 1, 35, 2, 196);
    fillW = constrain(fillW, 2, 196);
    tft.fillRect(22, 221, fillW, 10, 0xF206);
    tft.fillRect(22 + fillW, 221, 196 - fillW, 10, 0x0000);
  }
}
void updateKpsUI()
{
  tft.setTextSize(3);
  tft.setTextColor(0x055E, 0x0000);
  char buf[12];
  snprintf(buf, sizeof(buf), " %d ", sharedKps.load());
  tft.drawCentreString(buf, 120, 153, 1);
}

void drawScreen_1()
{
  tft.pushImage(0, 0, 240, 320, backgrounds[currentBg]);

  // Sensor Monitor Title & Bar Outline
  tft.setTextColor(0xF206);
  tft.setTextSize(1);
  tft.drawString("Sensor Monitor", 105, 4, 2);
  tft.drawRect(107, 22, 129, 23, 0xFFFF);

  // Rapid Trigger Label & Button
  tft.setTextColor(0x5C45);
  tft.drawString("Rapid Trigger On/Off", 48, 52, 2);
  updateRapidTriggerIndicator();

  // KPS Title & Box Outline
  tft.setTextColor(0x055E);
  tft.setTextSize(4);
  tft.drawString("KPS", 86, 116, 1);
  updateKpsUI();

  // Actuation Point Bar Outline & Initial Value
  if (sharedRapidTrigger)
  {
    tft.drawRect(20, 219, 200, 14, 0x4208);
    updateActuationUI();
  }

  // Background Switcher Label & Button
  tft.setTextSize(1);
  tft.setTextColor(0xF206);
  tft.drawString("Background switcher", 64, 272, 1);
  tft.fillEllipse(120, 296, 21, 14, 0xF206);

  lastSensorValue = -1;
}

void initUI()
{
  tft.init();
  tft.setRotation(0);
  tft.setTouch(calData);
  tft.setSwapBytes(true);
  drawScreen_1();
}

void updateUI()
{
  uint16_t x = 0, y = 0;

  // Handle Touchscreen Inputs
  if (tft.getTouch(&x, &y))
  {
    // Rapid Trigger Toggle
    if (x >= 85 && x <= 155 && y >= 65 && y <= 112 && (millis() - lastTouchTime > 300))
    {
      lastTouchTime = millis();
      sharedRapidTrigger = !sharedRapidTrigger;
      updateRapidTriggerIndicator();
      drawScreen_1();
      Serial.printf("Rapid Trigger: %s\n", sharedRapidTrigger ? "ON" : "OFF");
    }
    // Actuation Point Bar
    else if (x >= 20 && x <= 220 && y >= 210 && y <= 242)
    {
      if (sharedRapidTrigger)
      {
        int mappedTenths = map(x, 20, 220, 1, 35);
        float newPoint = constrain(mappedTenths, 1, 35) / 10.0;
        if (abs(newPoint - sharedActuationMm) >= 0.1)
        {
          sharedActuationMm = newPoint;
          updateActuationUI();
          Serial.printf("Actuation Point: %.1f mm\n", sharedActuationMm.load());
        }
      }
    }
    // Background Switcher
    else if (x >= 85 && x <= 155 && y >= 275 && y <= 315 && (millis() - lastTouchTime > 300))
    {
      lastTouchTime = millis();
      currentBg = (currentBg + 1) % totalBackgrounds;
      drawScreen_1();
      Serial.printf("Switched to background %d\n", currentBg);
    }
  }

  // Read sharedHallAdc from Core 0 and update green sensor bar
  int currentAdc = sharedHallAdc;
  if (abs(currentAdc - lastSensorValue) > 15)
  {
    lastSensorValue = currentAdc;
    int barWidth = map(currentAdc, 0, 4095, 0, 125);
    barWidth = constrain(barWidth, 0, 125);

    tft.fillRect(109, 24, barWidth, 19, 0x07E0);
    tft.fillRect(109 + barWidth, 24, 125 - barWidth, 19, 0x0000);
  }

  // Update KPS Display if changed by Core 0
  int currentKps = sharedKps;
  if (currentKps != lastKpsValue)
  {
    lastKpsValue = currentKps;
    updateKpsUI();
  }
}
