#include <protocol.h>
#include <packet.h>
#include <link.h>
#include <sensors.h>

//stuff i dont want to put in a library
bool imuInitialized = false;

Link link;
Sensors sensors;
IMU imu;
Packet packet;
HeartbeatPacket heartbeatPacket;
GyroPacket gyroPacket;

void setup(){
    link.initialize(14400);
    sensors.initialize();
    imuInitialized = imu.initialize(0x6a);
}

void loop(){
    link.read(); //updates byte buffer
    packet.newType = packet.parse(link);
    //reads current buffer, if there is a valid packet, return only its type
    switch (packet.newType){ //this does not check for CRC, implement CRC checks in the decode functions
        case heartbeatType:

            heartbeatPacket.decode(link);
            break;

        case noPacket:
            break;

        }

    //SENSOR UPDATES//
    if(imuInitialized){
        imu.read();
    }

    //SEND BLOCKS//
    if(heartbeatTelemetryEnabled && heartbeatPacket.isDue()){
        heartbeatPacket.update();
        link.send(heartbeatPacket.getData(), heartbeatLength);
    }
    
    if(imuInitialized && gyroTelemetryEnabled && gyroPacket.isDue()){
        imu.convert();
        gyroPacket.update(imu.data.timestamp, imu.data.gx, imu.data.gy, imu.data.gz);
        link.send(gyroPacket.getData(), gyroLength);
    }
}
