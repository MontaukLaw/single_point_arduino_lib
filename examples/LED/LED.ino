#include "SensorParser.h"
#include "Arduino.h"

SensorParser sensor;

void setup()
{
    Serial.begin(115200); // 调试串口
    sensor.begin(Serial, 115200);

    // 初始化Pin 13为输出
    pinMode(13, OUTPUT);

    // 拉低Pin 13
    digitalWrite(13, LOW);
}

void loop()
{
    sensor.update();

    float value;

    value = sensor.getLatestValue();
    Serial.print("Press value: ");
    Serial.println(value, 6);
    if (value < 200.0f)
    {
        digitalWrite(13, HIGH);
    }
    else
    {
        digitalWrite(13, LOW);
    }
}
