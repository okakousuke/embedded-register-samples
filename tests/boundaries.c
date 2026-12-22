#include <stdio.h>
#include "../registers.h"

#define CHECK(expr) do { if (!(expr)) { \
    fprintf(stderr, "line %d: %s failed\n", __LINE__, #expr); return 1; \
} } while (0)

int main(void) {
    CHECK(!has_fault(0) && !has_fault(1));
    CHECK(has_fault(2) && has_fault(3) && has_fault(255));
    CHECK(signed16(0) == 0 && signed16(0x7FFF) == 32767);
    CHECK(signed16(0x8000) == -32768L && signed16(0xFFFF) == -1);
    const uint8_t bytes[] = {0x80, 0xFF};
    CHECK(read_be(bytes) == 0x80FF && read_le(bytes) == 0xFF80);
    for (unsigned i = 0; i < 1024; ++i) {
        CHECK(low10((uint16_t)(i | 0xFC00u)) == i);
        CHECK(high10((uint16_t)((i << 6) | 63u)) == i);
    }
    for (unsigned i = 0; i < 256; ++i) {
        for (unsigned j = 0; j < 256; ++j) {
            unsigned result = after_w1c((uint8_t)i, (uint8_t)j);
            CHECK((result & j) == 0);
            CHECK((result ^ i) == (i & j));
        }
    }
    return 0;
}
