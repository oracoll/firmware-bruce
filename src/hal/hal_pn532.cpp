#include "hal_uart.h"

void hal_pn532_init() {
    hal_uart_send_frame(CMD_PN532_INIT, NULL, 0);
}

void hal_pn532_scan() {
    hal_uart_send_frame(CMD_PN532_SCAN, NULL, 0);
}
