#include "hal_uart.h"
#include "hal_gps.h"

static HAL_GPS_Data latest_gps = {0};
static bool gps_updated = false;

void hal_gps_read() {
    hal_uart_send_frame(CMD_GPS_READ, NULL, 0);
}

void hal_gps_update() {
    uint8_t cmd, status, len;
    uint8_t payload[256];
    if (hal_uart_poll_response(cmd, status, payload, len)) {
        if (cmd == CMD_GPS_READ && status == STATUS_OK && len >= sizeof(HAL_GPS_Data)) {
            memcpy(&latest_gps, payload, sizeof(HAL_GPS_Data));
            gps_updated = true;
        }
    }
}

bool hal_gps_get_latest(HAL_GPS_Data& data) {
    if (gps_updated) {
        data = latest_gps;
        gps_updated = false;
        return true;
    }
    return false;
}
