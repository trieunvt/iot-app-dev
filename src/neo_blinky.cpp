#include "neo_blinky.h"

void neo_blinky(void *pvParameters){
    Adafruit_NeoPixel strip(NEO_COUNT, NEO_PIN, NEO_GRB + NEO_KHZ800);
    strip.begin();
    strip.clear();
    strip.show();

    while(1) {                          
        for (int i = 0; i < 256; i++) {
            strip.setPixelColor(0, strip.Color(255, i, 0)); // đỏ -> vàng
            strip.show(); // Update the strip
            vTaskDelay(NEO_DELAY);
        }
        for (int i = 0; i < 256; i++) {
            strip.setPixelColor(0, strip.Color(255 - i, 255, 0)); // vàng -> xanh lá
            strip.show(); // Update the strip
            vTaskDelay(NEO_DELAY);
        }
        for (int i = 0; i < 256; i++) {
            strip.setPixelColor(0, strip.Color(0, 255, i)); // xanh lá -> cyan
            strip.show(); // Update the strip
            vTaskDelay(NEO_DELAY);
        }
        for (int i = 0; i < 256; i++) {
            strip.setPixelColor(0, strip.Color(0, 255 - i, 255)); // cyan -> xanh dương
            strip.show(); // Update the strip
            vTaskDelay(NEO_DELAY);
        }
        for (int i = 0; i < 256; i++) {
            strip.setPixelColor(0, strip.Color(i, 0, 255)); // xanh dương -> tím
            strip.show(); // Update the strip
            vTaskDelay(NEO_DELAY);
        }
        for (int i = 0; i < 256; i++) {
            strip.setPixelColor(0, strip.Color(255, 0, 255 - i)); // tím -> đỏ
            strip.show(); // Update the strip
            vTaskDelay(NEO_DELAY);
        }
    }
}
