#include "header.h"

typedef struct
{
    uint8_t *buf;
    size_t size;
    size_t head;
    size_t tail;
} rb_t;

bool rb_init(rb_t *rb, uint8_t *storage, size_t size_pow2)
{
    if (!rb)
        return false;

    if (!storage)
        return false;

    if (size_pow2 < 2 || (size_pow2 & (size_pow2 - 1) != 0))
        return false;

    rb->buf = storage;
    rb->size = size_pow2;

    rb->head = 0;
    rb->tail = 0;

    return true;
}

size_t rb_len(const rb_t *rb)
{
    size_t mask = rb->size - 1;

    return (rb->head - rb->tail) & mask;
}

bool rb_is_empty(const rb_t *rb)
{
    if (rb->head == rb->tail)
        return true;
    else
        return false;
}

bool rb_is_full(const rb_t *rb) // choose 1-slot-empty rule
{
    if ((rb->head + 1) & ((rb->size - 1) == rb->tail))
        return true;
    else
        return false;
}

bool rb_push(rb_t *rb, uint8_t v)
{
    if (rb_is_full(rb))
        return false;

    rb->buf[rb->head] = v;
    rb->head = (rb->head + 1) & (rb->size - 1);

    return true;
}

bool rb_pop(rb_t *rb, uint8_t *out)
{
    if (!rb || !out)
        return false;

    if (rb_is_empty(rb))
        return false;

    *out = rb->buf[rb->tail];
    rb->tail = (rb->tail + 1) & (rb->size - 1);

    return true;
}