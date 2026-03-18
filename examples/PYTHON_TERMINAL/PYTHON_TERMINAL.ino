#include "SensorParser.h"
#include "Arduino.h"

SensorParser sensor;

void setup()
{
    Serial.begin(115200); // 调试串口
    sensor.begin(Serial, 115200);

}

void loop()
{
    sensor.update();

    float value;

    value = sensor.getLatestValue();
    unsigned long t = millis();

    // 输出时间戳，加数据
    Serial.print(t);
    Serial.print(",");
    Serial.println(value, 6);

    delay(10);

}
