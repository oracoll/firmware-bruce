#ifndef __HAL_RADIO_H__
#define __HAL_RADIO_H__

#include <Arduino.h>

void hal_cc1101_init(float frequency);
void hal_cc1101_tx(float frequency, uint8_t* data, uint16_t len);
void hal_cc1101_rx_start(float frequency);
void hal_cc1101_rx_stop();

void hal_nrf24_init();
void hal_nrf24_tx(uint8_t channel, uint8_t* data, uint8_t len);
void hal_nrf24_rx_start(uint8_t channel);

#endif
