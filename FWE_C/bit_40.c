#include "header.h"

bool is_odd(uint32_t num)
{
    return (num & 1u) ? true : false;
}

void get_set_clear_toggle(uint32_t num, uint8_t n_bit)
{

    // get
    uint32_t get_bit = (num >> n_bit) & 1u;

    uint32_t exp_x = 0;

    num |= 1u << n_bit;

    num ^= (1u << n_bit);

    num &= ~(1u << n_bit);

    return;
}

// isolate/ clear last most bit set

uint32_t clear_rmb(uint32_t num)
{
    num = (num) & (num - 1);

    return (num);
}

uint32_t count_set_bit(uint32_t num)
{
    uint32_t counter = 0;

    while (num)
    {
        num &= num - 1;
        counter++;
    }

    return counter;
}

// parity

uint32_t parity(uint32_t num)
{
    uint8_t parity = 0;
    for (size_t i = 0; i < 32; i++)
    {
        parity ^= (num & 1u);
        num >>= 1;
    }

    return parity;
}

uint32_t rev_bit(uint32_t num)
{
    uint32_t output = 0;

    while (num)
    {
        output <<= 1;
        output |= (num & 1u);
        num >>= 1;
    }

    return output;
}

uint32_t rotate_left(uint32_t num, uint8_t n_bit)
{
    n_bit &= 31;

    return ((num << n_bit) | (num >> (32 - n_bit)));
}

void swap_2_num(uint32_t *a, uint32_t *b)
{
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;

    return;
}

bool is_pow_2(uint32_t num)
{
    if (num && !(num & (num - 1)))
    {
        return true;
    }
    else
    {
        return false;
    }
}

uint32_t extract(uint32_t x, int lo, int len)
{
    return (x >> lo) & ((1u << len) - 1);
}

uint32_t insert(uint32_t x, int lo, int len, uint32_t v)
{
    uint32_t m = ((1u << len) - 1) << lo;
    return (x & ~m) | ((v << lo) & m);
}

bool is_little()
{
    uint32_t v = 1;
    
    return *(uint8_t *)&v == 1;
}