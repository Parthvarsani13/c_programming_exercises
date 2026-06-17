#include "header.h"

typedef struct
{
    uint16_t seq; // 12-bit
    uint8_t frag; // 4-bit
} seqctl_t;

seqctl_t out = {0};

seqctl_t parse_seqctl(const uint8_t sc_le[2])
{
    uint16_t sc = ((uint16_t)(sc_le[0]) | (uint16_t)(sc_le[1]) << 8);

    out.seq = (uint16_t)( (sc >> 0) & 0x0FFF);
    out.frag = (uint16_t) ((sc >> 12) & 0x0F );

    return out;
}

bool seqno_less_12(uint16_t a, uint16_t b)
{
    if((a & 0x0FFF) == (b & 0x0FFF))
    {
        return false;
    }

    uint16_t diff = (uint16_t)((b - a) & 0x0FFF); // modulo 4096 distance from a to b
    
    return diff < 2048;
}