#include <stdio.h>
#include "../registers.h"

int main(void) {
    const uint8_t data[] = {0x12, 0x34};
    printf("BE=0x%04X  LE=0x%04X\n", (unsigned)read_be(data), (unsigned)read_le(data));
    return read_be(data) != 0x1234 || read_le(data) != 0x3412;
}
