#include <stdio.h>
#include "../registers.h"

int main(void) {
    const uint8_t data[] = {0xFF, 0xFE};
    uint16_t raw = read_be(data);
    printf("unsigned=%u  signed=%ld  temperature=%.1f C\n",
           (unsigned)raw, signed16(raw), signed16(raw) / 10.0);
    return signed16(raw) != -2;
}
