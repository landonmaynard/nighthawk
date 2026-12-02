### Heartbeat
3 bytes long, 2 start bytes, 1 id byte of 0x00, identical for both reciever and sender. bidirectional
## Echo Sending
### Gyro -
15 bytes long, 2 start bytes, 1 id of 0x01, 4 timestamp bytes, 2 bytes for each gyro axis, 1 counter byte, and 1 crc byte.