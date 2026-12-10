#pragma once
#include <stdint.h>
#include "protocol.h"
#include <Arduino.h>

class Link;

class Packet
{
private:

public:
    uint8_t parse(Link& link);
    uint8_t newType;
};

class HeartbeatPacket
{
private:
    const uint8_t packetHZ = 1;
    uint8_t data[heartbeatLength];
    uint32_t lastTransmission = micros();

public:
    void update();
    uint8_t getLength();
    const uint8_t* getData() const;
    bool isDue();
    void decode(Link& link);
    uint32_t lastTimeReceived;
};

class GyroPacket
{
private:
    const uint8_t packetHZ = 10;
    uint8_t packetCount = 0;
    uint8_t data[gyroLength]; //fill in how many

    uint32_t lastTransmission = micros();

    struct TimestampBytes{
        uint8_t byte1;
        uint8_t byte2;
        uint8_t byte3;
        uint8_t byte4;
    };

    struct GyroBytes{
        uint8_t x1;
        uint8_t x2;
        uint8_t y1;
        uint8_t y2;
        uint8_t z1;
        uint8_t z2;
    };

    TimestampBytes convertTimestamp(uint32_t timestamp);
    GyroBytes convertGyro(int16_t xData, int16_t yData, int16_t zData);

    uint8_t calculateCRC(uint8_t data[gyroUsefulLength]);

public:
    void update(uint32_t timestamp, int16_t xData, int16_t yData, int16_t zData);
    uint8_t getLength();
    const uint8_t* getData() const;
    bool isDue();
};