#include <stdio.h>
#include "../registers.h"

int main(void) {
    uint16_t low = 0x0041;
    uint16_t high = 0x1040;
    printf("low10=%u  high10=%u  unshifted=%u\n",
           low10(low), high10(high), (unsigned)high);
    return low10(low) != 65 || high10(high) != 65;
}
