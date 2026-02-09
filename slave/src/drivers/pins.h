#ifndef __SLAVE_PINS_H__
#define __SLAVE_PINS_H__

// SPI (CC1101 + NRF24)
#define SLAVE_SCK  18
#define SLAVE_MISO 19
#define SLAVE_MOSI 23
#define SLAVE_CC1101_CS 5
#define SLAVE_NRF24_CS  27
#define SLAVE_NRF24_CE  22

// I2C (PN532)
#define SLAVE_SDA 21
#define SLAVE_SCL 22

// IR
#define SLAVE_IR_TX 4
#define SLAVE_IR_RX 25

// GPS
#define SLAVE_GPS_RX 32
#define SLAVE_GPS_TX 33 // Corrected from 34

// RF433
#define SLAVE_RF433_TX 12
#define SLAVE_RF433_RX 13

#endif
