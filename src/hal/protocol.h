#ifndef __PROTOCOL_H__
#define __PROTOCOL_H__

#include <stdint.h>

#define FRAME_START_MASTER_1 0xAA
#define FRAME_START_MASTER_2 0x55
#define FRAME_START_SLAVE_1  0x55
#define FRAME_START_SLAVE_2  0xAA

enum Command : uint8_t {
    CMD_CC1101_INIT     = 0x01,
    CMD_CC1101_TX       = 0x02,
    CMD_CC1101_RX_START = 0x03,
    CMD_CC1101_RX_STOP  = 0x04,

    CMD_NRF24_INIT      = 0x10,
    CMD_NRF24_TX        = 0x11,
    CMD_NRF24_RX_START  = 0x12,

    CMD_IR_SEND         = 0x20,
    CMD_IR_CAPTURE      = 0x21,

    CMD_RF433_TX        = 0x30,
    CMD_RF433_RX_START  = 0x31,
    CMD_RF433_RX_STOP   = 0x32,

    CMD_GPS_READ        = 0x40,

    CMD_PN532_INIT      = 0x50,
    CMD_PN532_SCAN      = 0x51
};

enum Status : uint8_t {
    STATUS_OK           = 0x00,
    STATUS_BUSY         = 0x01,
    STATUS_ERROR        = 0x02,
    STATUS_UNSUPPORTED  = 0x03
};

#endif
