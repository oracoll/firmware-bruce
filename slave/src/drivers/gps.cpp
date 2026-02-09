#include "gps.h"
#include "pins.h"
#include <TinyGPS++.h>

TinyGPSPlus gps;
HardwareSerial GpsSerial(1);

void gps_init() {
    GpsSerial.begin(9600, SERIAL_8N1, SLAVE_GPS_RX, SLAVE_GPS_TX);
}

void gps_update() {
    while (GpsSerial.available()) {
        gps.encode(GpsSerial.read());
    }
}

uint8_t gps_get_data(uint8_t* payload) {
    struct {
        double lat;
        double lon;
        float alt;
        float speed;
        uint32_t satellites;
        uint8_t hour, minute, second;
        bool valid;
    } data;

    data.lat = gps.location.lat();
    data.lon = gps.location.lng();
    data.alt = gps.altitude.meters();
    data.speed = gps.speed.kmph();
    data.satellites = gps.satellites.value();
    data.hour = gps.time.hour();
    data.minute = gps.time.minute();
    data.second = gps.time.second();
    data.valid = gps.location.isValid();

    memcpy(payload, &data, sizeof(data));
    return sizeof(data);
}
