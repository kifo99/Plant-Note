#include "csm.h"

static int csmAnalogValue = 0;
static int moisturePercent = 0;

static const int DRY_VALUE = 1000;
static const int WET_VALUE = 3000;

static unsigned long lastUpdate = 0;
static const unsigned long UPDATE_INTERVAL = 30UL * 60UL * 1000UL;

void csmUpdate()
{
  unsigned long currentTime = millis();

  if (lastUpdate == 0 || currentTime - lastUpdate >= UPDATE_INTERVAL)
  {
    csmAnalogValue = analogRead(PIN_CSM);

    moisturePercent = map(
        csmAnalogValue,
        DRY_VALUE,
        WET_VALUE,
        0,
        100);

    moisturePercent = constrain(moisturePercent, 0, 100);

    lastUpdate = currentTime;
  }
}

int getCSMValue()
{
  return moisturePercent;
}
