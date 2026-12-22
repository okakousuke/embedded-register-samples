#include <stdio.h>
#include "../registers.h"

int main(void) {
    const uint8_t pending = 0x03; /* Both events are pending. */
    const uint8_t ack = 0x01;     /* Acknowledge only event 0. */
    uint8_t lost = after_w1c(pending, pending | ack);
    uint8_t kept = after_w1c(pending, ack);
    printf("pending=0x%02X  read-or-write=0x%02X  direct=0x%02X\n",
           (unsigned)pending, (unsigned)lost, (unsigned)kept);
    return lost != 0 || kept != 2;
}
