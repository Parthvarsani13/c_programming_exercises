#include "header.h"

#include <stdint.h>
#include <stddef.h>

#define DMA_DESC_COUNT 8
#define DMA_FLAG_VALID (1u << 0)
#define DMA_FLAG_WRAP (1u << 1)

/* Example: store length in upper 16 bits of ctrl */
#define DMA_LEN_SHIFT 16u
#define DMA_LEN_MASK (0xFFFFu << DMA_LEN_SHIFT)

typedef struct
{
    volatile uint32_t ctrl;     /* flags + byte count    */
    volatile uint32_t buf_addr; /* physical address      */
} DmaDesc;

typedef struct
{
    DmaDesc ring[DMA_DESC_COUNT];
    uint32_t write_idx; /* SW producer index     */
    uint32_t read_idx;  /* HW consumer index     */
} DmaRing;

static uint32_t dma_make_ctrl(uint16_t len, uint32_t idx)
{
    uint32_t ctrl = 0;

    ctrl |= ((uint32_t)len << DMA_LEN_SHIFT) & DMA_LEN_MASK;
    ctrl |= DMA_FLAG_VALID;

    if (idx == (DMA_DESC_COUNT - 1u))
    {
        ctrl |= DMA_FLAG_WRAP;
    }

    return ctrl;
}

void dma_ring_init(DmaRing *r)
{
    uint32_t i;

    if (r == NULL)
    {
        return;
    }

    r->write_idx = 0u;
    r->read_idx = 0u;

    for (i = 0u; i < DMA_DESC_COUNT; i++)
    {
        r->ring[i].buf_addr = 0u;
        r->ring[i].ctrl = (i == (DMA_DESC_COUNT - 1u)) ? DMA_FLAG_WRAP : 0u;
    }
}

int dma_submit(DmaRing *r, uint32_t phys, uint16_t len)
{
    uint32_t idx;
    uint32_t next;
    DmaDesc *d;

    if (r == NULL)
    {
        return -1;
    }

    if (len == 0u)
    {
        return -1;
    }

    idx = r->write_idx;
    next = (idx + 1u) % DMA_DESC_COUNT;

    /* Ring full: next SW slot would collide with HW consumer slot */
    if (next == r->read_idx)
    {
        return -1;
    }

    d = &r->ring[idx];

    /* Program address first */
    d->buf_addr = phys;

    /* Ensure buf_addr write is visible before VALID is set in ctrl */
    __asm__ volatile("" ::: "memory");

    /* Publish descriptor to hardware */
    d->ctrl = dma_make_ctrl(len, idx);

    r->write_idx = next;

    return (int)idx;
}

int dma_is_done(const DmaRing *r, uint32_t desc_idx)
{
    uint32_t ctrl;

    if (r == NULL || desc_idx >= DMA_DESC_COUNT)
    {
        return 0;
    }

    ctrl = r->ring[desc_idx].ctrl;

    /* Convention:
       VALID=1  -> owned by hardware / still active
       VALID=0  -> hardware consumed it / done
    */
    return ((ctrl & DMA_FLAG_VALID) == 0u) ? 1 : 0;
}