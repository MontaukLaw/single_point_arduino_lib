#include "SensorParser.h"
#include "Arduino.h"

SensorParser sensor;

void setup()
{
    Serial.begin(115200); // 调试串口
    sensor.begin(Serial, 115200);

    // 初始化Pin 2-8为输出
    pinMode(2, OUTPUT);
    pinMode(3, OUTPUT);
    pinMode(4, OUTPUT);
    pinMode(5, OUTPUT);
    pinMode(6, OUTPUT);
    pinMode(7, OUTPUT);
    pinMode(8, OUTPUT);

    // 拉低Pin 2-8
    digitalWrite(2, LOW);
    digitalWrite(3, LOW);
    digitalWrite(4, LOW);
    digitalWrite(5, LOW);
    digitalWrite(6, LOW);
    digitalWrite(7, LOW);
    digitalWrite(8, LOW);
}

void all_off(void)
{
    // 拉低Pin 2-8
    digitalWrite(2, LOW);
    digitalWrite(3, LOW);
    digitalWrite(4, LOW);
    digitalWrite(5, LOW);
    digitalWrite(6, LOW);
    digitalWrite(7, LOW);
    digitalWrite(8, LOW);
}

void loop()
{
    sensor.update();

    float value;

    value = sensor.getLatestValue();
    Serial.print("Press value: ");
    Serial.println(value, 6);
    all_off();
    if (value < 200.0f)
    {
        digitalWrite(2, HIGH);
    }
    else if (value > 200.0f && value < 300)
    {
        digitalWrite(2, HIGH);
        digitalWrite(3, HIGH);
    }
    else if (value > 300 && value < 400)
    {
        digitalWrite(2, HIGH);
        digitalWrite(3, HIGH);
        digitalWrite(4, HIGH);
    }
    else if (value > 400 && value < 500)
    {
        digitalWrite(2, HIGH);
        digitalWrite(3, HIGH);
        digitalWrite(4, HIGH);
        digitalWrite(5, HIGH);
    }
    else if (value > 500 && value < 600)
    {
        digitalWrite(2, HIGH);
        digitalWrite(3, HIGH);
        digitalWrite(4, HIGH);
        digitalWrite(5, HIGH);
        digitalWrite(6, HIGH);
    }
    else if (value > 600 && value < 700)
    {
        digitalWrite(2, HIGH);
        digitalWrite(3, HIGH);
        digitalWrite(4, HIGH);
        digitalWrite(5, HIGH);
        digitalWrite(6, HIGH);
        digitalWrite(7, HIGH);
    }
    else
    {
        digitalWrite(2, HIGH);
        digitalWrite(3, HIGH);
        digitalWrite(4, HIGH);
        digitalWrite(5, HIGH);
        digitalWrite(6, HIGH);
        digitalWrite(7, HIGH);
        digitalWrite(8, HIGH);
    }
    delay(100);
}
