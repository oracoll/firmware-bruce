#include "hal_uart.h"

void hal_rf433_tx(uint32_t frequency, uint64_t data, uint16_t bits, uint16_t pulse, uint8_t protocol, uint8_t repeat) {
    uint8_t payload[20];
    memcpy(payload, &frequency, 4);
    memcpy(payload + 4, &data, 8);
    payload[12] = (uint8_t)bits;
    memcpy(payload + 13, &pulse, 2);
    payload[15] = protocol;
    payload[16] = repeat;
    hal_uart_send_frame(CMD_RF433_TX, payload, 17);
}

void hal_rf433_tx_raw(uint32_t frequency, int* timings, uint16_t len) {
    uint8_t payload[256];
    memcpy(payload, &frequency, 4);
    uint8_t count = (uint8_t)len;
    if (count > 120) count = 120;
    payload[4] = count;
    for (int i = 0; i < count; i++) {
        int16_t t = (int16_t)timings[i];
        memcpy(payload + 5 + i*2, &t, 2);
    }
    hal_uart_send_frame(CMD_RF433_TX, payload, 5 + count * 2); // Use high bit of protocol or something to distinguish
}

void hal_rf433_rx_start(uint32_t frequency) {
    uint8_t payload[4];
    memcpy(payload, &frequency, 4);
    hal_uart_send_frame(CMD_RF433_RX_START, payload, 4);
}

void hal_rf433_rx_stop() {
    hal_uart_send_frame(CMD_RF433_RX_STOP, NULL, 0);
}
