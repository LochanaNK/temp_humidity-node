#include <Network.h>
#include <WiFi.h>
#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include "tasks.h"
#include "types.h"

QueueHandle_t telemetryQueue;
QueueHandle_t displayQueue;
static SensorTaskParameters sensorParams;

void setup()
{
  Serial.begin(115200);
  delay(2000);
  Serial.println("Botting temp and humidity node...");

  telemetryQueue = xQueueCreate(10, sizeof(TelemetryPayload));
  displayQueue = xQueueCreate(1, sizeof(TelemetryPayload));

  sensorParams.networkQueue = telemetryQueue;
  sensorParams.displayQueue = displayQueue;

  if (telemetryQueue == NULL)
  {
    while (true)
    {
      Serial.println("Failed to create telemetry queue");
    }
  }
  if (displayQueue == NULL)
  {
    while (true)
    {
      Serial.println("Failed to create display queue");
    }
  }

  xTaskCreate(SensorTask, "Sensor Task", 2048, (void *)&sensorParams, 1, NULL);
  xTaskCreate(DisplayTask, "Display Task", 4096, (void *)displayQueue, 1, NULL);
  xTaskCreate(NetworkTask, "NetTx", 8192, (void *)telemetryQueue, 2, NULL);
  xTaskCreate(WeatherTask, "Weather Task", 8192, (void*)&sensorParams, 1, NULL);
}

void loop()
{
  vTaskDelete(NULL);
}
