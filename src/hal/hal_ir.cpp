#include "hal_uart.h"

void hal_ir_send(uint8_t protocol, uint16_t bits, uint64_t data) {
    uint8_t payload[11];
    payload[0] = protocol;
    payload[1] = (uint8_t)bits;
    memcpy(payload + 2, &data, 8);
    // bits > 64 would need more, but uint64_t is enough for most
    hal_uart_send_frame(CMD_IR_SEND, payload, 10);
}

void hal_ir_send_raw(uint16_t frequency, uint16_t* data, uint16_t len) {
    uint8_t payload[256];
    memcpy(payload, &frequency, 2);
    uint16_t count = len;
    if (count > 120) count = 120; // limit due to UART frame size
    payload[2] = (uint8_t)count;
    for (int i = 0; i < count; i++) {
        memcpy(payload + 3 + i*2, &data[i], 2);
    }
    hal_uart_send_frame(CMD_IR_SEND, payload, 3 + count * 2);
    // Wait, protocol 255 could mean RAW
}

void hal_ir_capture_start() {
    hal_uart_send_frame(CMD_IR_CAPTURE, NULL, 0);
}
