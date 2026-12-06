#include <packet.h>
#include <link.h>
#include <sense.h>

Link link;
Packet packet;
HeartbeatPacket heartbeatPacket;
GyroPacket gyroPacket;
IMU imu;


void setup(){
    link.initialize(14400);
    if(!imu.initialize(0x6a)){
        delay(1); //add debugging
    }
}

void loop(){
    imu.read();
    link.read();
    packet.newType = packet.parse(link);
    switch (packet.newType){
        case heartbeatType:
            heartbeatPacket.decode(link);
            break;

        case noPacket:
            break;

        default:
            //not sure this can happen at all but add some debugging
            break;
        }

    if(heartbeatPacket.isDue()){
        heartbeatPacket.update();
        link.send(heartbeatPacket.getData(), heartbeatLength);
    }
    if(gyroPacket.isDue()){
        imu.convert();
        gyroPacket.update(imu.imuData.timestamp, imu.imuData.gx, imu.imuData.gy, imu.imuData.gz);
        link.send(gyroPacket.getData(), gyroLength);
        //git testing 
    }
}