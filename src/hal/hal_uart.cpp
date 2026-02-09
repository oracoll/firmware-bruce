#include "hal_uart.h"

#ifndef DUAL_ESP32_TX
#define DUAL_ESP32_TX 17
#endif
#ifndef DUAL_ESP32_RX
#define DUAL_ESP32_RX 16
#endif
#ifndef DUAL_ESP32_BAUD
#define DUAL_ESP32_BAUD 921600
#endif

HardwareSerial SlaveSerial(2);

void hal_uart_init() {
    SlaveSerial.begin(DUAL_ESP32_BAUD, SERIAL_8N1, DUAL_ESP32_RX, DUAL_ESP32_TX);
}

bool hal_uart_send_frame(uint8_t cmd, const uint8_t* payload, uint8_t len) {
    uint8_t header[4];
    header[0] = FRAME_START_MASTER_1;
    header[1] = FRAME_START_MASTER_2;
    header[2] = cmd;
    header[3] = len;

    uint8_t xor_val = cmd ^ len;
    for (int i = 0; i < len; i++) {
        xor_val ^= payload[i];
    }

    SlaveSerial.write(header, 4);
    if (len > 0) {
        SlaveSerial.write(payload, len);
    }
    SlaveSerial.write(xor_val);
    return true;
}

// Internal state for non-blocking receive
static enum {
    RX_STATE_IDLE,
    RX_STATE_START2,
    RX_STATE_CMD,
    RX_STATE_STATUS,
    RX_STATE_LEN,
    RX_STATE_PAYLOAD,
    RX_STATE_CRC
} rx_state = RX_STATE_IDLE;

static uint8_t rx_cmd, rx_status, rx_len, rx_crc, rx_idx;
static uint8_t rx_buffer[256];

bool hal_uart_poll_response(uint8_t& cmd, uint8_t& status, uint8_t* payload, uint8_t& len) {
    while (SlaveSerial.available()) {
        uint8_t b = SlaveSerial.read();
        switch (rx_state) {
            case RX_STATE_IDLE:
                if (b == FRAME_START_SLAVE_1) rx_state = RX_STATE_START2;
                break;
            case RX_STATE_START2:
                if (b == FRAME_START_SLAVE_2) rx_state = RX_STATE_CMD;
                else rx_state = RX_STATE_IDLE;
                break;
            case RX_STATE_CMD:
                rx_cmd = b;
                rx_state = RX_STATE_STATUS;
                break;
            case RX_STATE_STATUS:
                rx_status = b;
                rx_state = RX_STATE_LEN;
                break;
            case RX_STATE_LEN:
                rx_len = b;
                rx_idx = 0;
                if (rx_len > 0) rx_state = RX_STATE_PAYLOAD;
                else rx_state = RX_STATE_CRC;
                break;
            case RX_STATE_PAYLOAD:
                rx_buffer[rx_idx++] = b;
                if (rx_idx >= rx_len) rx_state = RX_STATE_CRC;
                break;
            case RX_STATE_CRC:
                rx_crc = b;
                uint8_t calc_xor = rx_cmd ^ rx_status ^ rx_len;
                for (int i = 0; i < rx_len; i++) calc_xor ^= rx_buffer[i];

                if (calc_xor == rx_crc) {
                    cmd = rx_cmd;
                    status = rx_status;
                    len = rx_len;
                    memcpy(payload, rx_buffer, rx_len);
                    rx_state = RX_STATE_IDLE;
                    return true;
                }
                rx_state = RX_STATE_IDLE;
                break;
        }
    }
    return false;
}
