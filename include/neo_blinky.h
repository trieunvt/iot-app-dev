#ifndef __NEO_BLINKY__
#define __NEO_BLINKY__

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define NEO_PIN 45
#define NEO_COUNT 1
#define NEO_DELAY 5

void neo_blinky(void *pvParameters);

#endif
