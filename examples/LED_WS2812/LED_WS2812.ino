#include "SensorParser.h"
#include "Arduino.h"
#include "RGBLed.h"

#define RGB_LED_PIN A0
#define RGB_LED_NUM 12 // 定义LED数量

SensorParser sensor;

// 12代表灯珠数量
RGBLed rgbLed(RGB_LED_PIN, RGB_LED_NUM);

void setup()
{
    Serial.begin(115200); // 调试串口
    sensor.begin(Serial, 115200);
    rgbLed.setBrightness(20); // 设置亮度为20（范围0-255）
}

void all_off(void)
{
    for(uint8_t i = 0; i < RGB_LED_NUM; i++)
    {
        rgbLed.setColorAt(i, 0, 0, 0); 
    }
    rgbLed.show();
}

void loop()
{
    sensor.update();
    float value;
    value = sensor.getLatestValue();
    Serial.print("Press value: ");
    Serial.println(value, 6);

    // rgbLed.setBrightness(20); // 设置亮度为最大
    // for(uint8_t i = 0; i < RGB_LED_NUM; i++)
    // {
    //     rgbLed.setPixelColor(i, 255, 255, 0); // 设置第i个灯珠为红色
    //     delay(500);
    //     rgbLed.show();
    // }
    
    // all_off();

    int light_led_num = value / 1000;

    if(light_led_num > RGB_LED_NUM){
        light_led_num = RGB_LED_NUM;
    }

    Serial.print("light_led_num ");
    Serial.println(light_led_num);

    // for(uint8_t i = 0; i < light_led_num; i++)
    // {
    //     rgbLed.setColorAt(i, 255, 255, 0); 
    // }
    // rgbLed.show();

    // 从青色到紫色
    // for(uint8_t i = 0; i < light_led_num; i++)
    // {
    //     uint8_t r = map(i, 0, RGB_LED_NUM - 1, 0, 255); // 从0到255
    //     uint8_t g = map(i, 0, RGB_LED_NUM - 1, 255, 0); // 从255到0
    //     uint8_t b = 255; // 固定为蓝色
    //     rgbLed.setColorAt(i, r, g, b); 
    // }
    // rgbLed.show();

    // 先归一化
    if(value > 12000){
        value = 12000;
    }

    float normalized_value = (value - 1) * 255 / 11999; // 将值归一化到0-255范围
    // 单独亮一颗灯珠, 从青色到紫色
    uint8_t r = normalized_value;
    uint8_t g = 255 - normalized_value;
    uint8_t b = 255;
    rgbLed.setColorAt(0, r, g, b); 
    rgbLed.show();

    // delay(10);
}
