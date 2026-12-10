#include <packet.h>
#include <link.h>
#include <sensors.h>

Link link;
Sensors sensors;
IMU imu;
Packet packet;
HeartbeatPacket heartbeatPacket;
GyroPacket gyroPacket;


void setup(){
    link.initialize(14400);
    sensors.initialize();
    imu.initialize(0x6a);
}

void loop(){
    //RECIEVER//
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////
    link.read();
    packet.newType = packet.parse(link); //reads current buffer, if there is a valid packet, return only its type

    switch (packet.newType){ //this does not check for CRC, implement CRC in the decode
        case heartbeatType:

            heartbeatPacket.decode(link);
            break;

        case noPacket:
            break;

        }


    //SENDER//
    ////////////////////////////////////////////////////////////////////////////////////
    imu.read();

    if(heartbeatPacket.isDue()){
        heartbeatPacket.update();
        link.send(heartbeatPacket.getData(), heartbeatLength);
    }
    
    if(gyroPacket.isDue()){
        imu.convert();
        gyroPacket.update(imu.imuData.timestamp, imu.imuData.gx, imu.imuData.gy, imu.imuData.gz);
        link.send(gyroPacket.getData(), gyroLength);
    }
}