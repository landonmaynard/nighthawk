from dataclasses import dataclass
from crccheck.crc import Crc8Smbus
from echo.groundstation.lib import protocol
import time

#data classes for each type of packet
@dataclass
class GyroSample:
    timestamp: int
    x: int
    y: int
    z: int

@dataclass
class HeartbeatSample:
    timestamp: float

class Packet:
    def __init__(self):
        pass
    def parse(self, buffer):
        if len(buffer) >= 3:
            if buffer[0] == protocol.startByte1 and buffer[1] == protocol.startByte2:
                packetType = buffer[2]
                match packetType:
                    case protocol.gyroType: #gyro packet
                        if len(buffer) >= protocol.gyroLength:
                            candidate = GyroPacket.decode(buffer[:protocol.gyroLength])
                            del buffer[:protocol.gyroLength]
                            return candidate
                    case protocol.heartbeatType:
                        if len(buffer) >= protocol.heartbeatLength:
                            candidate = HeartbeatPacket.decode()
                            del buffer[:protocol.heartbeatLength]
                            return candidate
                    case _: #default
                        buffer.pop(0)
                        return None
            else:
                buffer.pop(0)
        else:
            return None

class HeartbeatPacket:
    def __init__(self):
        self.data = bytes((protocol.startByte1, protocol.startByte2, protocol.heartbeatType))
        self.hz = 1
        self.lastTransmission = time.monotonic()

    @staticmethod
    def decode():
        sample = HeartbeatSample(timestamp=time.monotonic())
        return sample

    def getData(self):
        return self.data

    def isDue(self):
        if time.monotonic() - self.lastTransmission >= 1/self.hz:
            self.lastTransmission = time.monotonic()
            return True
        else:
            return False

class GyroPacket:
    def __init__(self):
        pass

    @staticmethod
    def decode(packetCandidate):
        calculatedCRC = Crc8Smbus.calc(packetCandidate[3:14])
        if calculatedCRC == packetCandidate[14]:
            timestamp = int.from_bytes(packetCandidate[3:7], 'big', signed=False)
            x = int.from_bytes(packetCandidate[7:9], 'big', signed=True)
            y = int.from_bytes(packetCandidate[9:11], 'big', signed=True)
            z = int.from_bytes(packetCandidate[11:13], 'big', signed=True)
            sample = GyroSample(timestamp=timestamp, x=x, y=y, z=z)
            return sample
        else:
            return None
