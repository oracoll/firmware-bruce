#ifndef __HAL_UART_H__
#define __HAL_UART_H__

#include <Arduino.h>
#include "protocol.h"

void hal_uart_init();
bool hal_uart_send_frame(uint8_t cmd, const uint8_t* payload, uint8_t len);
bool hal_uart_poll_response(uint8_t& cmd, uint8_t& status, uint8_t* payload, uint8_t& len);

#endif
