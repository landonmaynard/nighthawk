#pragma once
#include <stdint.h>
#include <vector>
#include <Arduino.h>
#include <Wire.h>

class Link
{

private:
    std::vector<uint8_t> buffer;

public:
    void initialize(uint32_t baud);
    void send(const uint8_t* data, uint8_t packetLength);
    void read();
    size_t getBufferSize();
    uint8_t getByte(size_t index);
    void pop();
};