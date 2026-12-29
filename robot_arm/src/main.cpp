#include <Arduino.h>

HardwareSerial servoBus(2);

#define RX_PIN 16
#define TX_PIN 17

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

void setup() {
    Serial.begin(115200);
    servoBus.begin(115200, SERIAL_8N1, RX_PIN, TX_PIN);

    delay(2000);

    setServoID(1, 5);// change this to set id's

    Serial.println("ID change command sent.");
}

void loop() {
}