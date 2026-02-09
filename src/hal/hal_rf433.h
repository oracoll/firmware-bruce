#ifndef __HAL_RF433_H__
#define __HAL_RF433_H__

#include <Arduino.h>

void hal_rf433_tx(uint32_t frequency, uint64_t data, uint16_t bits, uint16_t pulse, uint8_t protocol, uint8_t repeat);
void hal_rf433_tx_raw(uint32_t frequency, int* timings, uint16_t len);
void hal_rf433_rx_start(uint32_t frequency);
void hal_rf433_rx_stop();

#endif
