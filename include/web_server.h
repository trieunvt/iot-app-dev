#ifndef ___MAIN_SERVER__
#define ___MAIN_SERVER__

#include <Arduino.h>
#include <WebServer.h>
#include <WiFi.h>

#include "global.h"
#include "led_blinky.h"
#include "neo_blinky.h"

#define BOOT_PIN 0

void web_server_task(void *pvParameters);

#endif
