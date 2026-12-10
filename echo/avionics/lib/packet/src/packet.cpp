#include "packet.h"
#include <protocol.h>
#include <link.h>
#include <CRC.h>

uint8_t Packet::parse(Link& link){
    if(link.getBufferSize() >= 3){
        if(link.getByte(0) == 0xAA && link.getByte(1) == 0x55){
            switch (link.getByte(2))
            {
            case heartbeatType:
                if(link.getBufferSize() >= heartbeatLength){
                    return heartbeatType;
                }else{
                    return noPacket;
                }
            
            default:
                link.pop();

            }
        }else{
            link.pop();
        }
    }else{
        return noPacket;
    }
    return noPacket;
}

void HeartbeatPacket::update(){
    data[0] = startByte1;
    data[1] = startByte2;
    data[2] = heartbeatType;
}

const uint8_t* HeartbeatPacket::getData() const {
    return data;
}

bool HeartbeatPacket::isDue(){
    if(micros() - lastTransmission >= (1000000UL/packetHZ)){
        lastTransmission = micros();
        return true;
    }
    return false;
}

void HeartbeatPacket::decode(Link& link){
    lastTimeReceived = millis();
    for(uint8_t i = 1; i <= heartbeatLength; i++){
        link.pop();
    }
}

void GyroPacket::update(uint32_t timestamp, int16_t xData, int16_t yData, int16_t zData){
    data[0] = startByte1;
    data[1] = startByte2;
    data[2] = gyroType;
    TimestampBytes timestampBytes = convertTimestamp(timestamp);
    data[3] = timestampBytes.byte1;
    data[4] = timestampBytes.byte2;
    data[5] = timestampBytes.byte3;
    data[6] = timestampBytes.byte4;
    GyroBytes gyroBytes = convertGyro(xData, yData, zData);
    data[7] = gyroBytes.x1;
    data[8] = gyroBytes.x2;
    data[9] = gyroBytes.y1;
    data[10] = gyroBytes.y2;
    data[11] = gyroBytes.z1;
    data[12] = gyroBytes.z2;
    data[13] = packetCount++;
    data[14] = calculateCRC(data);
}

GyroPacket::TimestampBytes GyroPacket::convertTimestamp(uint32_t timestamp){
    TimestampBytes result;
    result.byte1 = timestamp >> 24;
    result.byte2 = (timestamp >> 16) & 0xFF;
    result.byte3 = (timestamp >> 8) & 0xFF;
    result.byte4 = timestamp & 0xFF;
    return result;
}

GyroPacket::GyroBytes GyroPacket::convertGyro(int16_t xData, int16_t yData, int16_t zData){
    GyroBytes result;
    result.x1 = xData >> 8;
    result.x2 = xData & 0xFF;
    result.y1 = yData >> 8;
    result.y2 = yData & 0xFF;
    result.z1 = zData >> 8;
    result.z2 = zData & 0xFF;
    return result;
}

uint8_t GyroPacket::calculateCRC(uint8_t data[]){
    uint8_t checksum = CRC::Calculate(
        &data[3],
        gyroUsefulLength,
        CRC::CRC_8()
    );
    return checksum;
}

const uint8_t* GyroPacket::getData() const {
    return data;
}

bool GyroPacket::isDue(){
    if(micros() - lastTransmission >= (1000000UL/packetHZ)){
        lastTransmission = micros();
        return true;
    }
    return false;
}
