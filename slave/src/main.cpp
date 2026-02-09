#include <Arduino.h>
#include "protocol/protocol.h"
#include "drivers/cc1101.h"
#include "drivers/nrf24.h"
#include "drivers/ir.h"
#include "drivers/rf433.h"
#include "drivers/gps.h"
#include "drivers/pn532.h"

#ifndef DUAL_ESP32_BAUD
#define DUAL_ESP32_BAUD 921600
#endif

void setup() {
    Serial.begin(115200); // For debug
    Serial2.begin(DUAL_ESP32_BAUD, SERIAL_8N1, 16, 17); // Master communication

    Serial.println("Bruce Slave Started");
}

uint8_t rx_buffer[256];
uint8_t rx_idx = 0;
uint8_t rx_state = 0;
uint8_t cmd, len, xor_val;

void send_response(uint8_t cmd, uint8_t status, const uint8_t* payload, uint8_t len) {
    uint8_t header[5];
    header[0] = FRAME_START_SLAVE_1;
    header[1] = FRAME_START_SLAVE_2;
    header[2] = cmd;
    header[3] = status;
    header[4] = len;

    uint8_t calc_xor = cmd ^ status ^ len;
    for (int i = 0; i < len; i++) calc_xor ^= payload[i];

    Serial2.write(header, 5);
    if (len > 0) Serial2.write(payload, len);
    Serial2.write(calc_xor);
}

void process_command(uint8_t cmd, uint8_t len, uint8_t* payload) {
    uint8_t status = STATUS_OK;
    uint8_t resp_payload[256];
    uint8_t resp_len = 0;

    switch (cmd) {
        case CMD_CC1101_INIT:
            if (len >= 4) {
                float freq;
                memcpy(&freq, payload, 4);
                cc1101_init(freq);
            } else status = STATUS_ERROR;
            break;
        case CMD_CC1101_TX:
            if (len >= 5) {
                float freq;
                memcpy(&freq, payload, 4);
                uint8_t data_len = payload[4];
                cc1101_tx(freq, payload + 5, data_len);
            } else status = STATUS_ERROR;
            break;
        case CMD_IR_SEND:
            if (len >= 10) {
                uint8_t protocol = payload[0];
                uint8_t bits = payload[1];
                uint64_t data;
                memcpy(&data, payload + 2, 8);
                ir_send(protocol, bits, data);
            } else status = STATUS_ERROR;
            break;
        case CMD_GPS_READ:
            resp_len = gps_get_data(resp_payload);
            break;
        // ... handle other commands
        default:
            status = STATUS_UNSUPPORTED;
            break;
    }

    send_response(cmd, status, resp_payload, resp_len);
}

void loop() {
    while (Serial2.available()) {
        uint8_t b = Serial2.read();
        switch (rx_state) {
            case 0: if (b == FRAME_START_MASTER_1) rx_state = 1; break;
            case 1: if (b == FRAME_START_MASTER_2) rx_state = 2; else rx_state = 0; break;
            case 2: cmd = b; rx_state = 3; break;
            case 3: len = b; rx_idx = 0; if (len > 0) rx_state = 4; else rx_state = 5; break;
            case 4:
                rx_buffer[rx_idx++] = b;
                if (rx_idx >= len) rx_state = 5;
                break;
            case 5:
                xor_val = b;
                uint8_t calc_xor = cmd ^ len;
                for (int i = 0; i < len; i++) calc_xor ^= rx_buffer[i];
                if (calc_xor == xor_val) {
                    process_command(cmd, len, rx_buffer);
                }
                rx_state = 0;
                break;
        }
    }

    // Background tasks for drivers
    gps_update();
    cc1101_update();
    rf433_update();
}
