#include <stdint.h>

// alignment is a power of two (1,2,4,8,...)
uint32_t align_up(uint32_t x, uint32_t alignment)
{
    if (alignment == 0u) {
        return 0u; // or x; but 0 is a common "invalid" signal
    }

    // If you want to be defensive (even though problem says power-of-two):
    if ((alignment & (alignment - 1u)) != 0u) {
        return 0u;
    }

    uint32_t mask = alignment - 1u;
    return (x + mask) & ~mask;
}
