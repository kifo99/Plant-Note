#include "dht_sensor.h"

static DHT dht(PIN_DHT, DHT_TYPE);

static float h = 0;
static float t = 0;
static float hic = 0;

void dhtInit()
{
  dht.begin();
}

void dhtUpdate()
{
  float nh = dht.readHumidity();
  float nt = dht.readTemperature();

  if (isnan(nh || isnan(nt)))
    return;

  h = nh;
  t = nt;
  hic = dht.computeHeatIndex(t, h, false);
}

float dhtGetTemp() { return t; }
float dhtGetHumidity() { return h; }
float dhtGetHIC() { return hic; }