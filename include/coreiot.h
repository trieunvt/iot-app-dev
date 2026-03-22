#ifndef __COREIOT_H__
#define __COREIOT_H__

#include <Arduino.h>
#include <Arduino_MQTT_Client.h>
#include <DHT20.h>
#include <ThingsBoard.h>
#include <WiFi.h>
#include <Wire.h>

#include "global.h"
#include "temp_humi_monitor.h"

void TaskWiFi(void *pvParameters);
void TaskIoT(void *pvParameters);
void TaskLEDControl(void *pvParameters);

#endif
