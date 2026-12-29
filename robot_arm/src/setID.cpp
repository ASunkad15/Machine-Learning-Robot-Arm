#include "servo.h"

void setServoID(uint8_t oldID, uint8_t newID) {
    uint8_t packet[7];

    packet[0] = 0x55;
    packet[1] = 0x55;
    packet[2] = oldID;
    packet[3] = 4;
    packet[4] = 13;
    packet[5] = newID;
    packet[6] = ~(oldID + 4 + 13 + newID);

    servoBus.write(packet, 7);
    servoBus.flush();
}
