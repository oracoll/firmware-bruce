#ifndef __GPS_H__
#define __GPS_H__
#include <Arduino.h>
void gps_init();
void gps_update();
uint8_t gps_get_data(uint8_t* payload);
#endif
