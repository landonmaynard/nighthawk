For right now, all values will be mapped into signed or unsigned (depends on data) integers depending on how big it is (Floats to ints of the same size)
Once I have all the packets made (right now I'm splitting each packet just per sensor, apart from the IMU, where gyro and accel will send seperately) I will combine the packets that send at similar times into one to save on frame bytes.

### Heartbeat
3 bytes long, 2 start bytes, 1 id byte of 0x00, identical for both reciever and sender. bidirectional
## Echo Sending
### Gyro -
15 bytes long, 2 start bytes, 1 id of 0x01, 4 timestamp bytes, 2 bytes for each gyro axis, 1 counter byte (possibly remove in favor of only having heartbeats have counters) , and 1 crc byte.
### Baro - 
Not sure exactly yet sizes, but 2 start bytes, 1 id of 0x02, 4 timestamp bytes, baro bytes, temp bytes, 1 crc byte