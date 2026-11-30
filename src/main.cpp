#include "main.h"

void setup()
{
  mainInit();
  oledInit();
  dhtInit();
}

void loop()
{
  csmUpdate();
  ldrUpdate();
  dhtUpdate();
  oledDraw();
}

void mainInit()
{
  Serial.begin(115200);
  analogSetAttenuation(ADC_11db);
}