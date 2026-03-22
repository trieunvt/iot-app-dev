#include <Arduino.h>

#include "led_blinky.h"
#include "neo_blinky.h"
#include "temp_humi_monitor.h"
#include "web_server.h"
#include "tiny_ml.h"
#include "coreiot.h"

void setup() {
  Serial.begin(115200);
  // xTaskCreate(led_blinky, "Task 1: LED Blinky", 2048, NULL, 2, NULL);
  // xTaskCreate(neo_blinky, "Task 2: RGB Blinky", 2048, NULL, 2, NULL);
  // xTaskCreate(temp_humi_monitor, "Task 3: DHT20", 4096, NULL, 2, NULL);
  // xTaskCreate(web_server_task, "Task 4: Web Server", 8192, NULL, 2, NULL);
  // xTaskCreate(tiny_ml_task, "Task 5: Tiny ML", 2048, NULL, 2, NULL);
  xTaskCreate(TaskWiFi, "Task 6: WiFi", 4096, NULL, 3, NULL);
  xTaskCreate(TaskIoT, "Task 7: IoT", 8192, NULL, 2, NULL);
  xTaskCreate(TaskLEDControl, "Task 8: LEDControl", 2048, NULL, 1, NULL);
}

void loop() {}
