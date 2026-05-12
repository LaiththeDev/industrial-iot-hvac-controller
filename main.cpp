#include <Arduino.h>

#include "shared.h"
#include "sensor.h"
#include "control.h"
#include "display.h"

HVACData hvacData;

SemaphoreHandle_t dataMutex;

void setup()
{
    Serial.begin(115200);

    delay(1000);

    Serial.println("Industrial HVAC Controller Starting...");

    dataMutex = xSemaphoreCreateMutex();

    if(dataMutex == NULL)
    {
        Serial.println("Mutex Creation Failed");

        return;
    }

    xTaskCreatePinnedToCore(
        sensorTask,
        "Sensor Task",
        4096,
        NULL,
        2,
        NULL,
        1
    );

    xTaskCreatePinnedToCore(
        controlTask,
        "Control Task",
        4096,
        NULL,
        3,
        NULL,
        1
    );

    xTaskCreatePinnedToCore(
        displayTask,
        "Display Task",
        4096,
        NULL,
        1,
        NULL,
        1
    );

    Serial.println("RTOS Tasks Started");
}
void loop()
{
    xSemaphoreTake(dataMutex, portMAX_DELAY);

    Serial.println("========== HVAC SYSTEM STATUS ==========");

    Serial.print("Temperature: ");
    Serial.print(hvacData.temperature);
    Serial.println(" C");

    Serial.print("ADC Value: ");
    Serial.println(hvacData.adcValue);

    Serial.print("Voltage: ");
    Serial.print(hvacData.voltage);
    Serial.println(" V");

    Serial.print("HVAC Relay: ");

    if(hvacData.coolingActive)
    {
        Serial.println("ON");
    }
    else
    {
        Serial.println("OFF");
    }

    Serial.print("Alarm Status: ");

    if(hvacData.alarmActive)
    {
        Serial.println("ACTIVE");
    }
    else
    {
        Serial.println("NORMAL");
    }

    Serial.print("Emergency Stop: ");

    if(hvacData.emergencyStop)
    {
        Serial.println("ENGAGED");
    }
    else
    {
        Serial.println("OFF");
    }

    Serial.print("Manual Override: ");

    if(hvacData.manualOverride)
    {
        Serial.println("ENABLED");
    }
    else
    {
        Serial.println("DISABLED");
    }

    Serial.println("========================================");
    Serial.println();

    xSemaphoreGive(dataMutex);

    vTaskDelay(2000 / portTICK_PERIOD_MS);
}