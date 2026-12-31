from lib import link as lnk
from lib import packet as pkt

link = lnk.Link()
packet = pkt.Packet()
heartbeatPacket = pkt.HeartbeatPacket()
gyroPacket = pkt.GyroPacket()

link.initialize("/dev/ttyUSB0", 14400)

while True:
    #RECIEVER#
    ###########################################################################
    recieved = link.read()
    newSample = packet.parse(recieved) #returns packet type if there is a valid packet, also no CRC
    match newSample:
        case None:
            pass
        case pkt.HeartbeatSample():
            heartbeatSample = pkt.HeartbeatSample(timestamp=newSample.timestamp)
        case pkt.GyroSample():
            gyroSample = pkt.GyroSample(timestamp = newSample.timestamp, x = newSample.x, y = newSample.y, z=newSample.z)

    #SENDER#
    ###########################################################################
    if heartbeatPacket.isDue():
        link.send(heartbeatPacket.getData())