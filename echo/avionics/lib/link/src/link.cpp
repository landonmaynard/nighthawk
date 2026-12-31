#include "link.h"
#include <Arduino.h>

void Link::initialize(uint32_t baud){
    Serial1.begin(baud);
    buffer.reserve(1024);

}

void Link::send(const uint8_t* data, uint8_t packetLength){
    Serial1.write(data, packetLength);
}

void Link::read(){
    if(Serial1.available()){
        int16_t reicieved = Serial1.read();
        if(buffer.size() < 1024){
            if(reicieved != -1){
                buffer.push_back(reicieved);
            }
        }else{
            buffer.erase(buffer.begin());
            if(reicieved != -1){
                buffer.push_back(reicieved);
            }
        }
    }
}

size_t Link::getBufferSize(){
    return buffer.size();
}

uint8_t Link::getByte(size_t index){
    if(buffer.size() > index){
        return buffer[index];
    }
    return -1;
}

void Link::pop(){
    if(buffer.size() >= 1){
        buffer.erase(buffer.begin());
    }
}
