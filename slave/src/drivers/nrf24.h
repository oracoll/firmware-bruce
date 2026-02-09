#ifndef __NRF24_H__
#define __NRF24_H__
#include <Arduino.h>
void nrf24_init();
void nrf24_tx(uint8_t channel, uint8_t* data, uint8_t len);
void nrf24_rx_start(uint8_t channel);
#endif
