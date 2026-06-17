#include "header.h"
#include "ring_buf.c"

// Writes up to n bytes from src into ring.
// Returns number of bytes actually written (0..n).
size_t rb_write(rb_t *rb, const uint8_t *src, size_t n)
{
    if(!rb)
        return NULL;

    if(!src)
        return NULL;

    if(n <= 0)
        return NULL;

    size_t mask = rb->size - 1;
    size_t written = 0;

    while(written < n)
    {
        size_t next_head = (rb->head + 1) & mask;
        if(next_head == rb->tail)
            break;

        rb->buf[rb->head & mask] = src[written];
        rb->head = next_head;
        written++;
    }

    return written;

}