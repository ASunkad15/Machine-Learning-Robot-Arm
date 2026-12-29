#include "servo.h"

HardwareSerial servoBus(2);

#define RX_PIN 16
#define TX_PIN 17

// true = Change ID
// false = Read positions
constexpr bool SET_ID_MODE = false;

void setup() {
    Serial.begin(115200);
    servoBus.begin(115200, SERIAL_8N1, RX_PIN, TX_PIN);

    delay(2000);

    if (SET_ID_MODE) {
        setServoID(2, 3);
        Serial.println("ID change command sent.");
    }
}

void loop() {
    if (SET_ID_MODE) return;

    for (int id = 1; id <= 5; id++) {
        int16_t position;

        if (readPosition(id, position)) {
            Serial.printf(
                "Motor %d: %d | %.2f degrees\n",
                id, position, position * 0.24f
            );
        } else {
            Serial.printf("Motor %d: No response\n", id);
        }
    }

    Serial.println("---------------------");
    delay(200);
}