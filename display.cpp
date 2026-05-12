#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#include "shared.h"
#include "display.h"

LiquidCrystal_I2C lcd(0x27, 16, 2);

void displayTask(void *parameter)
{
    lcd.init();

    lcd.backlight();

    while(true)
    {
        xSemaphoreTake(dataMutex, portMAX_DELAY);

        float temp = hvacData.temperature;

        bool cooling = hvacData.coolingActive;

        bool alarm = hvacData.alarmActive;

        bool stop = hvacData.emergencyStop;

        xSemaphoreGive(dataMutex);

        lcd.clear();

        if(stop)
        {
            lcd.setCursor(0, 0);

            lcd.print("OVERHEAT ALERT");

            lcd.setCursor(0, 1);

            lcd.print("SYSTEM LOCKED");
        }
        else
        {
            lcd.setCursor(0, 0);

            lcd.print("Temp:");

            lcd.print(temp);

            lcd.print("C");

            lcd.setCursor(0, 1);

            if(alarm)
            {
                lcd.print("ALARM ACTIVE");
            }
            else if(cooling)
            {
                lcd.print("COOLING ACTIVE");
            }
            else
            {
                lcd.print("SYSTEM NORMAL");
            }
        }

        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}