#ifndef SHARED_H
#define SHARED_H

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>


typedef struct {

    float temperature;

    int adcValue;

    float voltage;

    bool coolingActive;

    bool alarmActive;

    bool emergencyStop;
    bool manualOverride;

} HVACData;

extern HVACData hvacData;

extern SemaphoreHandle_t dataMutex;

#endif