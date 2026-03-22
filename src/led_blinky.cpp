#include "led_blinky.h"

void led_blinky(void *pvParameters){
  pinMode(LED_GPIO, OUTPUT);

  while(1) {
    for (size_t i = 0; i < LED_COUNT; i++) {
      for (size_t j = 0; j < i; j++) {
        digitalWrite(LED_GPIO, HIGH);  // turn the LED ON
        vTaskDelay(200);
        digitalWrite(LED_GPIO, LOW);  // turn the LED OFF
        vTaskDelay(200);
      }

      digitalWrite(LED_GPIO, HIGH);  // turn the LED ON
      vTaskDelay((i + 1) * 1000);
      digitalWrite(LED_GPIO, LOW);  // turn the LED OFF
      vTaskDelay(200);
    }
  }
}
