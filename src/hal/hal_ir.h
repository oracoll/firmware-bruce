#ifndef __HAL_IR_H__
#define __HAL_IR_H__

#include <Arduino.h>

void hal_ir_send(uint8_t protocol, uint16_t bits, uint64_t data);
void hal_ir_send_raw(uint16_t frequency, uint16_t* data, uint16_t len);
void hal_ir_capture_start();

#endif
