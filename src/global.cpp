#include "global.h"

float glob_temperature = 0;
float glob_humidity = 0;
String WIFI_SSID = "IPhone11ProMax";
String WIFI_PASS = "TrieuNVT";
boolean isWifiConnected = false;
SemaphoreHandle_t xSemaphoreTempHumi = xSemaphoreCreateBinary();
SemaphoreHandle_t xBinarySemaphoreInternet = xSemaphoreCreateBinary();
String anomaly_status = "Bình thường";

namespace {
struct TempHumiSemaphoreInitializer {
	TempHumiSemaphoreInitializer() {
		if (xSemaphoreTempHumi != NULL) {
			xSemaphoreGive(xSemaphoreTempHumi);
		}
	}
};

TempHumiSemaphoreInitializer g_tempHumiSemaphoreInitializer;
}

void setTempHumi(float temperature, float humidity) {
	if (xSemaphoreTake(xSemaphoreTempHumi, portMAX_DELAY) == pdTRUE) {
		glob_temperature = temperature;
		glob_humidity = humidity;
		xSemaphoreGive(xSemaphoreTempHumi);
	}
}

void getTempHumi(float &temperature, float &humidity) {
	if (xSemaphoreTake(xSemaphoreTempHumi, portMAX_DELAY) == pdTRUE) {
		temperature = glob_temperature;
		humidity = glob_humidity;
		xSemaphoreGive(xSemaphoreTempHumi);
	}
}

float getTemperature() {
	float temperature = 0;
	if (xSemaphoreTake(xSemaphoreTempHumi, portMAX_DELAY) == pdTRUE) {
		temperature = glob_temperature;
		xSemaphoreGive(xSemaphoreTempHumi);
	}
	return temperature;
}

float getHumidity() {
	float humidity = 0;
	if (xSemaphoreTake(xSemaphoreTempHumi, portMAX_DELAY) == pdTRUE) {
		humidity = glob_humidity;
		xSemaphoreGive(xSemaphoreTempHumi);
	}
	return humidity;
}
