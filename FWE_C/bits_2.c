#include "header.h"

uint32_t set_bit(uint32_t x, uint8_t k)
{
    if (k >= 32)
        return x;

    return (x | (1u << k));
}

uint32_t clear_bit_u32(uint32_t x, uint8_t k)
{
    if (k >= 32)
        return x;

    return (x & ~(1u << k));
}

uint32_t toggle_bit_u32(uint32_t x, uint8_t k)
{
    if (k >= 32)
        return x;

    return (x ^ (1u << k));
}

bool test_bit_u32(uint32_t x, uint8_t k)
{
    if (k >= 32)
        return false;

    return (x >> k) & 1u;
}

bool extract_bits_u32(uint32_t x, uint8_t hi, uint8_t lo, uint32_t *out)
{
    uint32_t low_mask = (1u << lo) - 1;
    uint32_t high_mask = (1u << hi + 1) - 1;

    uint32_t mask = (low_mask ^ high_mask);

    *out = (x & mask) << lo;

    return true;
}

bool is_power_of_two_u32(uint32_t x)
{
    if (x == 0)
        return false;

    if (x == 1)
        return true;

    return (x && !(x & (x - 1)));
}

uint8_t popcount_u32(uint32_t x)
{
    if (!x)
        return 0;

    uint8_t count = 0;

    while (x & (x - 1))
    {
        count++;
    }

    return count;
}

uint32_t rotl_u32(uint32_t x, uint8_t r)
{
    if (r > 8 && r < 256)
        r %= 8;

    uint32_t left_portion = (x << r) & 0xFFFFFFFFu;
    uint32_t right_portion = (x >> (8 - r)) & 0xFFFFFFFFu;

    return (left_portion | right_portion);
}

uint32_t rotr_u32(uint32_t x, uint8_t r)
{
    if (r > 31)
        r %= 32;

    uint32_t right_portion = (x << r) & 0xFFFFFFFFu;
    uint32_t left_portion = (x >> (32 - r)) & 0xFFFFFFFFu;

    return (left_portion | right_portion);
}

uint8_t reverse_bits_u8(uint8_t b)
{
    if (!b)
        return 0;

    uint8_t rev = 0;

    for (int i = 0; i < 8; i++)
    {
        rev <<= 1;
        rev |= (b & 1u);
        b >>= 1;
    }

    return rev;
}

uint32_t swap_fields_u32(uint32_t x, uint8_t p, uint8_t q, uint8_t w)
{
    if (w == 0)
        return x;
    if (w >= 32)
    {
        // only valid if p==0 and q==0 in real life; but per assumptions w>0, keep simple
        return x;
    }

    uint32_t mask = (1u << w) - 1u;

    uint32_t a = (x >> p) & mask;
    uint32_t b = (x >> q) & mask;

    uint32_t diff = a ^ b;
    x ^= (diff << p);
    x ^= (diff << q);
    return x;
}

uint32_t set_range_u32(uint32_t x, uint8_t hi, uint8_t lo)
{
    // hi:lo -> set to 1
    // create mask = (1u << (hi - low + 1)) - 1
    // and do oring with x | mask

    uint32_t mask = ((1u << (hi - lo + 1)) - 1) << lo;

    return (x | mask);
}

uint32_t clear_range_u32(uint32_t x, uint8_t hi, uint8_t lo)
{
    uint32_t mask = ((1u << (hi - lo + 1)) - 1) << lo;

    return (x & ~mask);
}

void parse_qos_ctrl(uint16_t qc, uint8_t *tid, uint8_t *ack_policy)
{
    if (!tid || !ack_policy)
        return;

    *tid = (uint8_t)qc & 0x0F;
    *ack_policy = ((uint8_t)qc >> 5) & 0x03;

    return;
}

uint8_t xor8(const uint8_t *buf, size_t len)
{
    if (!buf)
        return 0;

    if (!len)
        return 0;

    uint8_t count = 0;

    uint8_t res = 0;

    uint8_t i = 16;

    while (i--)
    {
        res ^= buf[count++];
    }

    return res;
}


