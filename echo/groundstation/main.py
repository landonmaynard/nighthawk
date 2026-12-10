from lib.link import Link
from lib import packet as pkt
link = Link()
packet = pkt.Packet()
heartbeatPacket = pkt.HeartbeatPacket()
gyroPacket = pkt.GyroPacket()

link.initialize("/dev/ttyUSB0", 14400)

while True:
    recieved = link.read()
    newSample = packet.parse(recieved)
    match newSample:
        case None:
            pass
        case pkt.HeartbeatSample():
            heartbeatSample = pkt.HeartbeatSample(timestamp=newSample.timestamp)
        case pkt.GyroSample():
            gyroSample = pkt.GyroSample(timestamp = newSample.timestamp, x = newSample.x, y = newSample.y, z=newSample.z)

    if heartbeatPacket.isDue():
        link.send(heartbeatPacket.getData())