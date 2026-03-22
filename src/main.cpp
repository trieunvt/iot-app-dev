#include <Arduino.h>

#include "led_blinky.h"

void setup() {
  Serial.begin(115200);
  xTaskCreate(led_blinky, "Task 1: LED Blinky", 2048, NULL, 2, NULL);
}

void loop() {}
