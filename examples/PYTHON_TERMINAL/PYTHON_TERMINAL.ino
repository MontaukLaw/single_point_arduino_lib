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
    
    // 输出纯数字，每次一行
    Serial.println(value, 6);

    delay(10);

}
