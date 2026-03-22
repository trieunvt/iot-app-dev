#include "coreiot.h"

constexpr char THINGSBOARD_SERVER[] = "app.coreiot.io";
constexpr uint16_t THINGSBOARD_PORT = 1883U;
constexpr char TOKEN[] = "ionvacIaaKm7Qs96Eamy";

constexpr uint32_t MAX_MESSAGE_SIZE = 1024U;
WiFiClient wifiClient;
Arduino_MQTT_Client mqttClient(wifiClient);
ThingsBoard tb(mqttClient, MAX_MESSAGE_SIZE);

constexpr int LED_PIN = 48;
volatile bool attributesChanged = false;

RPC_Response setLedSwitchState(const RPC_Data &data) {
    Serial.println("[INFO ] Received Switch state!");
    bool newState = data;
    Serial.print("[INFO ] Switch state change: ");
    Serial.println(newState);
    digitalWrite(LED_PIN, newState);
    attributesChanged = true;
    return RPC_Response("setLedSwitchValue", newState);
}

const std::array<RPC_Callback, 1U> callbacks = {
    RPC_Callback{"setLedSwitchValue", setLedSwitchState}
};

constexpr char BLINKING_INTERVAL_ATTR[] = "blinkingInterval";
constexpr uint16_t BLINKING_INTERVAL_MS_MIN = 10U;
constexpr uint16_t BLINKING_INTERVAL_MS_MAX = 60000U;
volatile uint16_t blinkingInterval = 1000U;
constexpr char LED_STATE_ATTR[] = "ledState";
volatile bool ledState = false;

void processSharedAttributes(const Shared_Attribute_Data &data) {
    for (auto it = data.begin(); it != data.end(); ++it) {
        if (strcmp(it->key().c_str(), BLINKING_INTERVAL_ATTR) == 0) {
            const uint16_t new_interval = it->value().as<uint16_t>();
            if (new_interval >= BLINKING_INTERVAL_MS_MIN && new_interval <= BLINKING_INTERVAL_MS_MAX) {
                blinkingInterval = new_interval;
                Serial.print("Blinking interval is set to: ");
                Serial.println(new_interval);
            }
        } else if (strcmp(it->key().c_str(), LED_STATE_ATTR) == 0) {
            ledState = it->value().as<bool>();
            digitalWrite(LED_PIN, ledState);
            Serial.print("LED state is set to: ");
            Serial.println(ledState);
        }
    }
    attributesChanged = true;
}

constexpr std::array<const char *, 2U> SHARED_ATTRIBUTES_LIST = {
    LED_STATE_ATTR,
    BLINKING_INTERVAL_ATTR
};

const Shared_Attribute_Callback attributes_callback(
  &processSharedAttributes, SHARED_ATTRIBUTES_LIST.cbegin(), SHARED_ATTRIBUTES_LIST.cend()
);
const Attribute_Request_Callback attribute_shared_request_callback(
  &processSharedAttributes, SHARED_ATTRIBUTES_LIST.cbegin(), SHARED_ATTRIBUTES_LIST.cend()
);

constexpr int16_t telemetrySendInterval = 10000U;
volatile int ledMode = 0;
uint32_t previousStateChange;

constexpr int SDA_PIN = GPIO_NUM_11;
constexpr int SCL_PIN = GPIO_NUM_12;

void InitWiFi() {
  Serial.println("[INFO ] Connecting to AP ...");
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("[INFO ] Connected to AP!");
}

void TaskWiFi(void *pvParameters) {
  InitWiFi();
  while (1) {
    if (WiFi.status() != WL_CONNECTED) {
      InitWiFi();
    }
    vTaskDelay(pdMS_TO_TICKS(60000U));
  }
}

void TaskIoT(void *pvParameters) {
  Wire.begin(SDA_PIN, SCL_PIN);
  dht20.begin();
  uint32_t lastTelemetrySend = 0;
  while (1) {
    vTaskDelay(pdMS_TO_TICKS(10));
    if (WiFi.status() == WL_CONNECTED) {
      if (!tb.connected()) {
        Serial.print("[INFO ] Connecting to: ");
        Serial.print(THINGSBOARD_SERVER);
        Serial.print(" with token ");
        Serial.println(TOKEN);
        if (!tb.connect(THINGSBOARD_SERVER, TOKEN, THINGSBOARD_PORT)) {
          Serial.println("[ERROR] Failed to connect!");
          continue;
        }

        tb.sendAttributeData("macAddress", WiFi.macAddress().c_str());
        Serial.println("[INFO ] Subscribing for RPC ...");
        if (!tb.RPC_Subscribe(callbacks.cbegin(), callbacks.cend())) {
          Serial.println("[ERROR] Failed to subscribe for RPC!");
          continue;
        }

        if (!tb.Shared_Attributes_Subscribe(attributes_callback)) {
          Serial.println("[ERROR] Failed to subscribe for shared attribute updates!");
          continue;
        }

        Serial.println("[INFO ] Subscribe done!");
        if (!tb.Shared_Attributes_Request(attribute_shared_request_callback)) {
          Serial.println("[ERROR] Failed to request for shared attributes!");
          return;
        }
      }

      if (attributesChanged) {
          attributesChanged = false;
          tb.sendAttributeData(LED_STATE_ATTR, digitalRead(LED_PIN));
      }

      // Send telemetry every 10 seconds
      if (millis() - lastTelemetrySend >= telemetrySendInterval) {
        lastTelemetrySend = millis();
        dht20.read();
        float temperature = dht20.getTemperature();
        float humidity = dht20.getHumidity();

        if (isnan(temperature) || isnan(humidity)) {
          Serial.println("[ERROR] Failed to read from DHT20 sensor!");
        } else {
          Serial.print("[INFO ] Temperature: ");
          Serial.print(temperature);
          Serial.print(" °C, Humidity: ");
          Serial.print(humidity);
          Serial.println(" %");

          tb.sendTelemetryData("temperature", temperature);
          tb.sendTelemetryData("humidity", humidity);
        }

        tb.sendAttributeData("rssi", WiFi.RSSI());
        tb.sendAttributeData("channel", WiFi.channel());
        tb.sendAttributeData("bssid", WiFi.BSSIDstr().c_str());
        tb.sendAttributeData("localIp", WiFi.localIP().toString().c_str());
        tb.sendAttributeData("ssid", WiFi.SSID().c_str());
      }

      tb.loop();
    }
  }
}

void TaskLEDControl(void *pvParameters) {
  pinMode(LED_PIN, OUTPUT);
  while (1) {
    if (ledMode == 1 && millis() - previousStateChange > blinkingInterval) {
      previousStateChange = millis();
      digitalWrite(LED_PIN, !digitalRead(LED_PIN));
      Serial.print("[INFO ] LED state changed to: ");
      Serial.println(digitalRead(LED_PIN));
    }
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}
