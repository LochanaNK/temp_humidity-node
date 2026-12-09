#include "tasks.h"
#include "types.h"
#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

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
            Serial.printf("[Display] %.1f C | %.1f %%\n", currentData.temperature, currentData.humidity);
            display.clearDisplay();
            display.setTextSize(1);
            display.setCursor(0,4);
            display.printf("Node ID: %d", currentData.node_id);

            display.setTextSize(2);
            display.setCursor(0, 20);
            display.printf("T: %.1f C", currentData.temperature);

            display.setCursor(0, 40);
            display.printf("H: %.1f %%", currentData.humidity);
            display.display();
        }
    }
}