#ifndef __GLOBAL_H__
#define __GLOBAL_H__

#include <Arduino.h>

extern float glob_temperature;
extern float glob_humidity;
extern String WIFI_SSID;
extern String WIFI_PASS;
extern boolean isWifiConnected;
extern SemaphoreHandle_t xSemaphoreTempHumi;
extern SemaphoreHandle_t xBinarySemaphoreInternet;
extern String anomaly_status;

void setTempHumi(float temperature, float humidity);
void getTempHumi(float &temperature, float &humidity);
float getTemperature();
float getHumidity();

#endif
