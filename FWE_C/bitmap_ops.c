#include "header.h"

// neww method of doing it 
bool bitmap_test(const uint32_t *bm, size_t bit)
{
    size_t word = bit >> 5;          // / 32
    size_t off  = bit & 31u;         // % 32
    return (bm[word] & (1u << off)) != 0;
}


bool bitmap_test(const uint32_t *bm, size_t bit)
{
    if(*bm & 1 << bit)
        return 1;
    else    
        return 0;
}

void bitmap_set(uint32_t *bm, size_t bit)
{
    *bm |= (1 << bit);
}

void bitmap_clear(uint32_t *bm, size_t bit)
{
    *bm &= ~(1 << bit);
}

// Return index of first set bit in [0, nbits).
// Return -1 if none set.
int bitmap_find_first_set(const uint32_t *bm, size_t nbits)
{
    if(bm[0] & 1)
        return 1;
    else   
        return 0;
}
