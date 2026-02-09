#ifndef __RF433_H__
#define __RF433_H__
#include <Arduino.h>
void rf433_init();
void rf433_tx(uint32_t freq, uint64_t data, uint16_t bits, uint16_t pulse, uint8_t protocol, uint8_t repeat);
void rf433_update();
#endif
