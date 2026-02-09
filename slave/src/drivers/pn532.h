#ifndef __PN532_H__
#define __PN532_H__
#include <Arduino.h>
void pn532_init();
bool pn532_scan(uint8_t* uid, uint8_t& uidLen);
#endif
