#include "servo.h"

bool readPosition(uint8_t id, int16_t &position) {
    uint8_t packet[6] = {
        0x55, 0x55, id, 3, 28,
        (uint8_t)~(id + 3 + 28)
    };

    while (servoBus.available()) {
        servoBus.read();
    }

    servoBus.write(packet, 6);
    servoBus.flush();

    uint8_t response[8] = {};
    unsigned long start = millis();

    while (millis() - start < 30) {
        if (servoBus.available()) {
            memmove(response, response + 1, 7);
            response[7] = servoBus.read();

            if (response[0] != 0x55 ||
                response[1] != 0x55 ||
                response[2] != id ||
                response[3] != 5 ||
                response[4] != 28) {
                continue;
            }

            uint8_t sum = 0;

            for (int i = 2; i < 8; i++) {
                sum += response[i];
            }

            if (sum != 0xFF) {
                continue;
            }

            position = (int16_t)(
                response[5] | (response[6] << 8)
            );

            return true;
        }
    }

    return false;
}
