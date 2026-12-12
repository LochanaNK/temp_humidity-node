#include <Arduino.h>
#include "types.h"
#include "tasks.h"

void SensorTask(void *pvParameters)
{
    TelemetryTaskParameters *params = (TelemetryTaskParameters *)pvParameters;
    QueueHandle_t queue = (QueueHandle_t)pvParameters;

    TelemetryPayload data = {1, 0, 20.0, 50.0};

    while (1)
    {
        data.node_id = 001;
        data.timestamp = millis();
        data.temperature += random(-10, 40) / 10.0;
        data.humidity += random(-5, 6) / 10.0;

        if (xQueueSend(params->networkQueue, &data, (TickType_t)100) != pdPASS)
        {
            Serial.println("Network queue full. Dropping data.");
        }

        xQueueOverwrite(params->displayQueue, &data);

        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}