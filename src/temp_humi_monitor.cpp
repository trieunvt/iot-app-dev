#include "temp_humi_monitor.h"

DHT20 dht20;

void temp_humi_monitor(void *pvParameters){
    Adafruit_NeoPixel strip(NEO_COUNT, NEO_PIN, NEO_GRB + NEO_KHZ800);
    strip.begin();
    strip.clear();
    strip.show();

    Wire.begin(11, 12);
    Serial.begin(115200);
    dht20.begin();

    while (1){
        dht20.read();
        float temperature = dht20.getTemperature(); // Read temperature data (Celsius)
        float humidity = dht20.getHumidity(); // Read humidity data (%)

        // Check if any reads failed
        if (isnan(temperature) || isnan(humidity)) {
            Serial.println("[ERROR] Failed to read from the DHT20 sensor!");
            temperature = humidity = -1;
            // strip.setPixelColor(0, strip.Color(255, 0, 0));
            // strip.show();
        } else {
            // strip.setPixelColor(0, strip.Color(0, 255, 0));
            // strip.show();
        }

        // Update shared variables for temperature and humidity data
        setTempHumi(temperature, humidity);

        // Print the results
        Serial.printf("[INFO ] Humidity: %.2f %% | Temperature: %.2f°C\n", humidity, temperature);
        vTaskDelay(DHT20_DELAY);
    }
}
