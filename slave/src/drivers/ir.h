#ifndef __IR_H__
#define __IR_H__
#include <Arduino.h>
void ir_send(uint8_t protocol, uint8_t bits, uint64_t data);
void ir_update();
#endif
