#include "pn532.h"
#include "pins.h"
#include <Wire.h>
#include <Adafruit_PN532.h>

Adafruit_PN532 nfc(SLAVE_SDA, SLAVE_SCL);

void pn532_init() {
    nfc.begin();
    nfc.SAMConfig();
}

bool pn532_scan(uint8_t* uid, uint8_t& uidLen) {
    return nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLen, 100);
}
