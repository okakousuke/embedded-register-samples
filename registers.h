#ifndef REGISTER_SAMPLES_H
#define REGISTER_SAMPLES_H

#include <stdint.h>

enum { BUSY_FLAG = 1, FAULT_FLAG = 2 };

static inline int has_fault(uint8_t status) {
    return (status & FAULT_FLAG) != 0;
}

/* Assemble bytes explicitly, independent of the host byte order. */
static inline uint16_t read_be(const uint8_t bytes[2]) {
    return (uint16_t)(((unsigned)bytes[0] << 8) | bytes[1]);
}

static inline uint16_t read_le(const uint8_t bytes[2]) {
    return (uint16_t)(((unsigned)bytes[1] << 8) | bytes[0]);
}

/* Interpret the wire format without an out-of-range signed cast. */
static inline long signed16(uint16_t raw) {
    return raw < 0x8000u ? (long)raw : (long)raw - 65536L;
}

/* Model the device response to a write. All eight bits are W1C. */
static inline uint8_t after_w1c(uint8_t pending, uint8_t written) {
    return (uint8_t)(pending & ~written);
}

static inline unsigned low10(uint16_t word) {
    return word & 0x03FFu;
}

static inline unsigned high10(uint16_t word) {
    return word >> 6;
}

#endif
