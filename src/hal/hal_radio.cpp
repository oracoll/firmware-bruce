#include "hal_uart.h"

void hal_cc1101_init(float frequency) {
    uint8_t payload[4];
    memcpy(payload, &frequency, 4);
    hal_uart_send_frame(CMD_CC1101_INIT, payload, 4);
}

void hal_cc1101_tx(float frequency, uint8_t* data, uint16_t len) {
    if (len > 250) len = 250; // Max payload size limit
    uint8_t payload[256];
    memcpy(payload, &frequency, 4);
    payload[4] = (uint8_t)len;
    memcpy(payload + 5, data, len);
    hal_uart_send_frame(CMD_CC1101_TX, payload, len + 5);
}

void hal_cc1101_rx_start(float frequency) {
    uint8_t payload[4];
    memcpy(payload, &frequency, 4);
    hal_uart_send_frame(CMD_CC1101_RX_START, payload, 4);
}

void hal_cc1101_rx_stop() {
    hal_uart_send_frame(CMD_CC1101_RX_STOP, NULL, 0);
}

void hal_nrf24_init() {
    hal_uart_send_frame(CMD_NRF24_INIT, NULL, 0);
}

void hal_nrf24_tx(uint8_t channel, uint8_t* data, uint8_t len) {
    uint8_t payload[256];
    payload[0] = channel;
    payload[1] = len;
    memcpy(payload + 2, data, len);
    hal_uart_send_frame(CMD_NRF24_TX, payload, len + 2);
}

void hal_nrf24_rx_start(uint8_t channel) {
    uint8_t payload[1] = {channel};
    hal_uart_send_frame(CMD_NRF24_RX_START, payload, 1);
}
