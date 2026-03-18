#include "SensorParser.h"
#include "Arduino.h"

SensorParser sensor;
#define LED_PIN 3

void setup()
{
    Serial.begin(115200); // 调试串口
    sensor.begin(Serial, 115200);

    // 初始化Pin 3为PWM引脚
    pinMode(LED_PIN, OUTPUT);
    
}

void loop()
{
    sensor.update();

    float value;

    value = sensor.getLatestValue();
    Serial.print("Press value: ");
    Serial.println(value, 6);
    
    // 根据压力值调整LED亮度
    int brightness = map(value, 0, 1200, 0, 255); // 将压力值映射到0-255范围
    brightness = constrain(brightness, 0, 255); // 确保亮度在有效范围内
    analogWrite(LED_PIN, brightness); // 设置LED亮度
}