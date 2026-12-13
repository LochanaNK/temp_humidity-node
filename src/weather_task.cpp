#include "tasks.h"
#include "types.h"
#include "secrets.h"
#include <Arduino.h>
#include <ArduinoJson.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

static const char *owm_api_key = OWM_API_KEY;
static const char *lat = OWM_LAT;
static const char *lon = OWM_LON;
static const char *base_url = OWM_BASE_URL;
static const TickType_t POLL_INTERVAL = 1UL * 60UL * 1000UL;

static bool fetchWeatherAndAqi(float &tempC, float &humidity, uint8_t &aqi)
{
    if (WiFi.status() != WL_CONNECTED)
    {
        Serial.println("WiFi disconnected. Reconnecting...");
        return false;
    }

    WiFiClientSecure client;
    client.setInsecure();
    HTTPClient http;

    String weatherUrl = String(base_url) + "weather?lat=" + lat + "&lon=" + lon + "&appid=" + owm_api_key;

    http.begin(client, weatherUrl);

    int weatherCode = http.GET();
    if (weatherCode != HTTP_CODE_OK)
    {
        Serial.printf("Failed to fetch weather data. HTTP code: %d\n", weatherCode);
        http.end();
        return false;
    }

    JsonDocument weatherDoc;
    DeserializationError weatherError = deserializeJson(weatherDoc, http.getString());
    http.end();
    if (weatherError)
    {
        Serial.printf("Failed to parse weather JSON: %s\n", weatherError.c_str());
        return false;
    }

    tempC = weatherDoc["main"]["temp"] | 0.0f;
    humidity = weatherDoc["main"]["humidity"] | 0.0f;

    String aqiUrl = String(base_url) + "air_pollution?lat=" + lat + "&lon=" + lon + "&appid=" + owm_api_key;
    http.begin(client, aqiUrl);
    int aqiCode = http.GET();
    if (aqiCode != HTTP_CODE_OK)
    {
        Serial.printf("Failed to fetch AQI data. HTTP code: %d\n", aqiCode);
        http.end();
        return false;
    }

    JsonDocument aqiDoc;
    DeserializationError aqiError = deserializeJson(aqiDoc, http.getString());
    http.end();
    if (aqiError)
    {
        Serial.printf("Failed to parse AQI JSON: %s\n", aqiError.c_str());
        return false;
    }

    aqi = aqiDoc["list"][0]["main"]["aqi"] | 0;
    return true;
}

void WeatherTask(void *pvParameters)
{
    TelemetryTaskParameters *params = (TelemetryTaskParameters *)pvParameters;
    TelemetryPayload payload = {1, 0, 0.0f, 0.0f, 0};

    while (true)
    {
        float tempC = 0.0f;
        float humidity = 0.0f;
        uint8_t aqi = 0;

        if (fetchWeatherAndAqi(tempC, humidity, aqi))
        {
            payload.node_id = 1;
            payload.timestamp = millis();
            payload.temperature = tempC;
            payload.humidity = humidity;
            payload.aqi = aqi;

            Serial.printf("[WeatherTask] T: %.1f C | H: %.1f %% | AQI: %d\n", payload.temperature, payload.humidity, payload.aqi);

            if (params && params->networkQueue)
            {
                xQueueSend(params->networkQueue, &payload, pdMS_TO_TICKS(100));
            }
            if (params && params->displayQueue)
            {
                xQueueOverwrite(params->displayQueue, &payload);
            }
            vTaskDelay(POLL_INTERVAL);
        }
        else
        {
            Serial.println("[WeatherTask] Failed to fetch weather or AQI data. Retrying in 10 seconds...");
            vTaskDelay(pdMS_TO_TICKS(10000));
        }
    }
}
