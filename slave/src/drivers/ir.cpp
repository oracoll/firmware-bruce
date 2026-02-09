#include "ir.h"
#include <IRsend.h>
#include <IRrecv.h>

IRsend irsend(4); // Example pin
IRrecv irrecv(5); // Example pin

void ir_send(uint8_t protocol, uint8_t bits, uint64_t data) {
    irsend.send((decode_type_t)protocol, data, bits);
}

void ir_update() {
    // Handle capture
}
