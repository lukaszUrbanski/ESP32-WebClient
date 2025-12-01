#pragma once 

#include <DHT.h>

#define DHTPIN 4
#define DHTTYPE DHT11
#define TEMP_READ_PERIOD_MS 2000

void DHTInit();
float getTempInC();