#ifndef __GLOBAL_H__
#define __GLOBAL_H__

#include <Arduino.h>

void setTempHumi(float temperature, float humidity);
void getTempHumi(float &temperature, float &humidity);
float getTemperature();
float getHumidity();

extern SemaphoreHandle_t xSemaphoreTempHumi;

#endif
