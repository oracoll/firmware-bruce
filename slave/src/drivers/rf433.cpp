#include "rf433.h"
#include <RCSwitch.h>

RCSwitch mySwitch = RCSwitch();

void rf433_init() {
    // Default pins
    mySwitch.enableTransmit(12);
    mySwitch.enableReceive(13);
}

void rf433_tx(uint32_t freq, uint64_t data, uint16_t bits, uint16_t pulse, uint8_t protocol, uint8_t repeat) {
    // Note: freq handling would need CC1101 if using CC1101 for 433
    mySwitch.setProtocol(protocol);
    mySwitch.setPulseLength(pulse);
    mySwitch.setRepeatTransmit(repeat);
    mySwitch.send(data, bits);
}

void rf433_update() {
    if (mySwitch.available()) {
        // Buffer received data
        mySwitch.resetAvailable();
    }
}
