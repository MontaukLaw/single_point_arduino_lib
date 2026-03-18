#include "SensorParser.h"

SensorParser::SensorParser()
{
    _serial = nullptr;
    _state = 0;
    _index = 0;
    _latestValue = 0.0f;
    _hasValue = false;
    _newData = false;

    memset(_valueHistory, 0, sizeof(_valueHistory));
    _historyIndex = 0;
}

void SensorParser::begin(HardwareSerial &serialPort, unsigned long baudrate)
{
    _serial = &serialPort;
    _serial->begin(baudrate);
}

void SensorParser::update()
{
    if (_serial == nullptr)
        return;

    while (_serial->available() > 0)
    {
        uint8_t ch = _serial->read();

        switch (_state)
        {
        case 0:
            // 等待第1个包头 0x23
            if (ch == 0x23)
            {
                _state = 1;
            }
            break;

        case 1:
            // 等待第2个包头 0x24
            if (ch == 0x24)
            {
                _state = 2;
                _index = 0;
            }
            else if (ch == 0x23)
            {
                // 连续遇到0x23，保持等待第二个包头
                _state = 1;
            }
            else
            {
                _state = 0;
            }
            break;

        case 2:
            // 接收6字节payload
            _payload[_index++] = ch;
            if (_index >= 6)
            {
                parsePayload();
                _state = 0;
                _index = 0;
            }
            break;

        default:
            _state = 0;
            _index = 0;
            break;
        }
    }
}

void SensorParser::parsePayload()
{
    long intPart = ((long)_payload[0] << 16) |
                   ((long)_payload[1] << 8) |
                   (long)_payload[2];

    long fracPart = ((long)_payload[3] << 16) |
                    ((long)_payload[4] << 8) |
                    (long)_payload[5];

    _latestValue = (float)intPart + (float)fracPart / 1000000.0f;

    // 更新历史值
    _valueHistory[_historyIndex] = _latestValue;
    _historyIndex = (_historyIndex + 1) % 200;

    _hasValue = true;
    _newData = true;
}

bool SensorParser::hasValue() const
{
    return _hasValue;
}

bool SensorParser::available() const
{
    return _newData;
}

bool SensorParser::readValue(float &value)
{
    if (_newData)
    {
        value = _latestValue;
        _newData = false;
        return true;
    }
    return false;
}

float SensorParser::getLatestValue() const
{
    return _latestValue;
}

float SensorParser::get200AverageValue() const
{

    float sum = 0.0f;
    for (int i = 0; i < 200; i++)
    {
        sum += _valueHistory[i];
    }
    return sum / 200.0f;
}