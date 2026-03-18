#include "SensorParser.h"
#include "Arduino.h"
#include "TM1650.h"
#include <Wire.h>

SensorParser sensor;
TM1650 tm_4display;

void setup()
{
    Wire.begin();
    Serial.begin(115200);
    sensor.begin(Serial, 115200);
    tm_4display.init();
    delay(1000);
}

void loop()
{
    sensor.update();

    float value = sensor.getLatestValue();

    Serial.print("Press value: ");
    Serial.println(value, 6);

    int displayValue = (int)value;

    if (displayValue > 9999) {
        displayValue = 9999;
    }
    if (displayValue < 0) {
        displayValue = 0;
    }

    char displayStr[5];   // 4个字符 + 结尾'\0'
    snprintf(displayStr, sizeof(displayStr), "%4d", displayValue);

    tm_4display.displayString(displayStr);

    delay(1);
}