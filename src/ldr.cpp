#include "ldr.h"

static int analogValue = 0;
static int brightnessPercent = 0;
static const char *lightStatus = "Unknown";

static const int BRIGHT_MAX = 500;
static const int LIGHT_MAX = 1500;
static const int DIM_MAX = 2800;
static const int RAW_BRIGHTEST = 80;
static const int RAW_DARKEST = 3500;

void ldrUpdate()
{
  analogValue = analogRead(PIN_LDR);

  brightnessPercent = map(
      analogValue,
      RAW_BRIGHTEST,
      RAW_DARKEST,
      100,
      0);

  brightnessPercent = constrain(brightnessPercent, 0, 100);

  if (analogValue < BRIGHT_MAX)
    lightStatus = "Bright";
  else if (analogValue < LIGHT_MAX)
    lightStatus = "Light";
  else if (analogValue < DIM_MAX)
    lightStatus = "Dim";
  else
    lightStatus = "Dark";
}

const char *getLightStatus()
{
  return lightStatus;
}