# Telemetry Packets

Right now values are mapped into signed or unsigned integers (floats packed as same-size ints) and sent one packet per sensor (gyro and accel separate). Once everything works, packets that send at the same time will be combined to save header bytes.

## Heartbeat (`0x00`) — 3 bytes, bidirectional
| Start | ID |
|---|---|
| 2 bytes | `0x00` (1 byte) |

Identical for both sender and receiver.

## Gyro (`0x01`) — 15 bytes
| Start | ID | Timestamp | Gyro X/Y/Z | Counter | CRC |
|---|---|---|---|---|---|
| 2 bytes | `0x01` (1 byte) | 4 bytes | 6 bytes (2 each) | 1 byte* | 1 byte |

*\*May remove in favor of only having counters on heartbeats.*

## Baro (`0x02`) — size TBD
| Start | ID | Timestamp | Pressure | Temp | CRC |
|---|---|---|---|---|---|
| 2 bytes | `0x02` (1 byte) | 4 bytes | TBD | TBD | 1 byte |
