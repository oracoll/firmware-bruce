#include "cc1101.h"
#include <ELECHOUSE_CC1101_SRC_DRV.h>

void cc1101_init(float freq) {
    ELECHOUSE_cc1101.Init();
    ELECHOUSE_cc1101.setMHZ(freq);
}

void cc1101_tx(float freq, uint8_t* data, uint8_t len) {
    ELECHOUSE_cc1101.setMHZ(freq);
    ELECHOUSE_cc1101.SendData(data, len);
}

void cc1101_update() {
    // Poll for RX if needed
}
