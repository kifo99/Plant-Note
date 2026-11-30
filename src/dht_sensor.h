#pragma once
#include <Arduino.h>
#include <DHT.h>
#include "pins.h"
#include "config.h"

void dhtInit();
void dhtUpdate();
float dhtGetTemp();
float dhtGetHumidity();
float dhtGetHIC();