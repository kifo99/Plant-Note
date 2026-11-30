
#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "oled.h"
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "icons.h"
#include "csm.h"
#include "dht_sensor.h"
#include "ldr.h"

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HIGHT, &Wire, OLED_RESET);

void oledInit()
{
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS))
  {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;)
      ;
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.display();
}

void oledDraw()
{
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  // Soil moisture
  display.drawBitmap(0, 0, getSprout(), 16, 16, WHITE);
  display.setCursor(20, 4);
  display.print("MOIST: ");
  display.print(getCSMValue());
  display.print("%");

  // Humidity
  display.drawBitmap(0, 16, getDrop(), 16, 16, WHITE);
  display.setCursor(20, 20);
  display.print("HUM: ");
  display.print(dhtGetHumidity());
  display.print("%");

  // Light
  display.drawBitmap(0, 32, getSun(), 16, 16, WHITE);
  display.setCursor(20, 36);
  display.print("LIGHT: ");
  display.print(getLightStatus());

  // Temperature
  display.drawBitmap(0, 48, getTermmeter(), 16, 16, WHITE);
  display.setCursor(20, 52);
  display.print("TEMP: ");
  display.print(dhtGetTemp());
  display.write(248);
  display.print("C");

  display.display();
}
