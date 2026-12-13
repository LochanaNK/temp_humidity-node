#include "tasks.h"
#include "types.h"
#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

static const char *aqiLabel(uint8_t aqi)
{
    switch (aqi)
    {
    case 1:
        return "GOOD";
    case 2:
        return "FAIR";
    case 3:
        return "MOD";
    case 4:
        return "POOR";
    case 5:
        return "V.POOR";
    default:
        return "UNK";
    }
}

void DisplayTask(void *pvParameters)
{
    QueueHandle_t queue = (QueueHandle_t)pvParameters;
    TelemetryPayload currentData;

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

    Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

    Wire.begin(8, 9);
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
    {
        Serial.println(F("SSD1306 allocation failed"));
        vTaskDelete(NULL);
    }

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    // display.setTextWrap(false);

    while (true)
    {
        if (xQueueReceive(queue, &currentData, portMAX_DELAY) == pdPASS)
        {
            float tempC = (currentData.temperature > 100.0f)
                              ? (currentData.temperature - 273.15f)
                              : currentData.temperature;

            Serial.printf("[Display] %.1f C | %.1f %%\n", tempC, currentData.humidity);
            display.clearDisplay();
            display.setTextSize(1);
            display.setCursor(0, 4);
            display.printf("Node: %d | AQI: %s", currentData.node_id, aqiLabel(currentData.aqi));

            display.setTextSize(2);
            display.setCursor(0, 20);
            display.printf("T: %.1f C", tempC);

            display.setCursor(0, 40);
            display.printf("H: %.1f %%", currentData.humidity);
            display.display();
        }
    }
}