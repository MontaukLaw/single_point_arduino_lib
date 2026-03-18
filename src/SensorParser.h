#ifndef SENSOR_PARSER_H
#define SENSOR_PARSER_H

#include <Arduino.h>

class SensorParser
{
public:

    SensorParser();

    void begin(HardwareSerial &serialPort, unsigned long baudrate = 115200);

    // 在 loop() 里反复调用，用于处理串口流
    void update();

    // 是否收到过有效数据
    bool hasValue() const;

    // 是否有“新数据”到达
    bool available() const;

    // 读取最新值，读取后会清除 newData 标志
    bool readValue(float &value);

    // 不清除标志，直接获取最近一次值
    float getLatestValue() const;
    
    // 获取最近200次值的平均值
    float get200AverageValue() const;

private:
    HardwareSerial *_serial;

    uint8_t _state;
    uint8_t _index;
    uint8_t _payload[6];

    float _latestValue;
    bool _hasValue;
    bool _newData;

    float _valueHistory[200];
    int _historyIndex = 0;

    void parsePayload();

};

#endif