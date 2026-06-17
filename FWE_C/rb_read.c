#include "header.h"
#include "ring_buf.c"

// Reads up to n bytes from ring into dst.
// Returns number of bytes actually read (0..n).
size_t rb_read(rb_t *rb, uint8_t *dst, size_t n)
{
    if(rb == NULL)
        return NULL;

    if(dst == NULL)
        return NULL;

    size_t mask = rb->size - 1;
    size_t read = 0;

    while(read < n)
    {
        size_t next_tail = (rb->tail + 1) & mask;
        if(rb->tail == rb->head)
            break;

        dst[read] = rb->buf[rb->tail];
        rb->tail = next_tail;
        read++;
    }

    return read;

}