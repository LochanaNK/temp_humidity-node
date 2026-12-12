#pragma once
#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

//data structure declaration

struct __attribute__((packed)) TelemetryPayload
{
    uint8_t node_id;
    uint32_t timestamp;
    float temperature;
    float humidity;
    uint8_t aqi;
};


struct TelemetryTaskParameters{
    QueueHandle_t networkQueue;
    QueueHandle_t displayQueue;
};