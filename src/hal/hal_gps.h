#ifndef __HAL_GPS_H__
#define __HAL_GPS_H__

#include <Arduino.h>

struct HAL_GPS_Data {
    double lat;
    double lon;
    float alt;
    float speed;
    uint32_t satellites;
    uint8_t hour, minute, second;
    bool valid;
};

void hal_gps_read();
void hal_gps_update();
bool hal_gps_get_latest(HAL_GPS_Data& data);

#endif
