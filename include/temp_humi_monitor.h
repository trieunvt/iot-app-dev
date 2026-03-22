#ifndef __TEMP_HUMI_MONITOR__
#define __TEMP_HUMI_MONITOR__

#include <Arduino.h>

#include "global.h"
#include "DHT20.h"
#include "neo_blinky.h"

#define DHT20_DELAY 5000

extern DHT20 dht20;

void temp_humi_monitor(void *pvParameters);

#endif
