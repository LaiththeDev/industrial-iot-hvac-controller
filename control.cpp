#include <Arduino.h>

#include "shared.h"
#include "control.h"

#define LED_PIN 2
#define BUZZER_PIN 15
#define BUTTON_PIN 18

volatile bool interruptTriggered = false;

volatile unsigned long lastInterruptTime = 0;

void IRAM_ATTR emergencyISR()
{
    unsigned long currentTime = millis();

    if(currentTime - lastInterruptTime > 300)
    {
        interruptTriggered = true;

        lastInterruptTime = currentTime;
    }
}

void controlTask(void *parameter)
{
    pinMode(LED_PIN, OUTPUT);

    pinMode(BUZZER_PIN, OUTPUT);

    pinMode(BUTTON_PIN, INPUT_PULLUP);

    attachInterrupt(
        digitalPinToInterrupt(BUTTON_PIN),
        emergencyISR,
        FALLING
    );

    while(true)
    {
        if(interruptTriggered)
        {
            interruptTriggered = false;

            xSemaphoreTake(dataMutex, portMAX_DELAY);

            hvacData.emergencyStop = true;

            hvacData.alarmActive = true;

            hvacData.manualOverride = true;

            digitalWrite(BUZZER_PIN, HIGH);

            digitalWrite(LED_PIN, LOW);

            Serial.println("EVENT: Emergency Button Interrupt");

            xSemaphoreGive(dataMutex);
        }

        xSemaphoreTake(dataMutex, portMAX_DELAY);

        float temp = hvacData.temperature;

        if(!hvacData.manualOverride)
        {
            if(temp >= 30)
            {
                hvacData.coolingActive = true;

                digitalWrite(LED_PIN, HIGH);
            }
            else
            {
                hvacData.coolingActive = false;

                digitalWrite(LED_PIN, LOW);
            }

            if(temp >= 40)
            {
                hvacData.alarmActive = true;

                hvacData.emergencyStop = true;

                digitalWrite(BUZZER_PIN, HIGH);
            }
            else
            {
                hvacData.alarmActive = false;

                hvacData.emergencyStop = false;

                hvacData.manualOverride = false;

                digitalWrite(BUZZER_PIN, LOW);
            }
        }
        else
        {
            if(temp < 40)
            {
                hvacData.manualOverride = false;

                hvacData.alarmActive = false;

                hvacData.emergencyStop = false;

                digitalWrite(BUZZER_PIN, LOW);

                Serial.println("EVENT: System Reset");
            }
        }

        xSemaphoreGive(dataMutex);

        vTaskDelay(500 / portTICK_PERIOD_MS);
    }
}