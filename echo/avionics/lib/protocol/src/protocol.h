#pragma once
#include <stdint.h>

enum : bool {
    heartbeatTelemetryEnabled = true,
    gyroTelemetryEnabled = true,
};

enum : uint8_t {
    startByte1 = 0xAA,
    startByte2 = 0x55,
    noPacket = 0xFF,
    heartbeatType = 0x00,
    heartbeatLength = 3,
    gyroType = 0x01,
    gyroLength = 15,
    gyroUsefulLength = 11,
};
