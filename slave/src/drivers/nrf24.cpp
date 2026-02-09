#include "nrf24.h"
#include "pins.h"
#include <RF24.h>

RF24 radio(SLAVE_NRF24_CE, SLAVE_NRF24_CS);

void nrf24_init() {
    radio.begin();
    radio.setPALevel(RF24_PA_LOW);
}

void nrf24_tx(uint8_t channel, uint8_t* data, uint8_t len) {
    radio.setChannel(channel);
    radio.stopListening();
    radio.write(data, len);
}

void nrf24_rx_start(uint8_t channel) {
    radio.setChannel(channel);
    radio.startListening();
}
