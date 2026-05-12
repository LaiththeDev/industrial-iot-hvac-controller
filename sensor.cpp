#include <Arduino.h>
#include <DHT.h>

#include "shared.h"
#include "sensor.h"

#define DHTPIN 4
#define DHTTYPE DHT22

#define ADC_PIN 34

DHT dht(DHTPIN, DHTTYPE);

const int sampleCount = 10;

int samples[sampleCount];

int sampleIndex = 0;

void sensorTask(void *parameter)
{
    dht.begin();

    for(int i = 0; i < sampleCount; i++)
    {
        samples[i] = 0;
    }

    while(true)
    {
        float temp = dht.readTemperature();

        if(isnan(temp))
        {
            Serial.println("DHT Read Failed");

            vTaskDelay(1000 / portTICK_PERIOD_MS);

            continue;
        }

        int rawADC = analogRead(ADC_PIN);

        samples[sampleIndex] = rawADC;

        sampleIndex++;

        if(sampleIndex >= sampleCount)
        {
            sampleIndex = 0;
        }

        int total = 0;

        for(int i = 0; i < sampleCount; i++)
        {
            total += samples[i];
        }

        int filteredADC = total / sampleCount;

        float voltage =
        (filteredADC / 4095.0) * 3.3;

        xSemaphoreTake(dataMutex, portMAX_DELAY);

        hvacData.temperature = temp;

        hvacData.adcValue = filteredADC;

        hvacData.voltage = voltage;

        xSemaphoreGive(dataMutex);

        Serial.print("Sensor Temp: ");
        Serial.print(temp);

        Serial.print(" | Filtered ADC: ");
        Serial.println(filteredADC);

        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}