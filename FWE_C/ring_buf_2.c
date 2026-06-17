#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct
{
    uint8_t *buf;
    size_t cap;
    size_t head; // next write
    size_t tail; // next read
    size_t used; // bytes stored
} ring_t;

bool ring_init(ring_t *r, uint8_t *storage, size_t cap)
{
    if (!r || !storage || cap == 0)
        return false;

    r->buf = storage;
    r->cap = cap;
    r->head = 0;
    r->tail = 0;
    r->used = 0;
    return true;
}

static inline size_t ring_space(const ring_t *r) { return r->cap - r->used; }

size_t ring_write(ring_t *r, const uint8_t *src, size_t n, bool drop_oldest)
{
    if (!r || !src || n == 0 || r->cap == 0)
        return 0;

    // If overwriting allowed and n > cap, keep only the last cap bytes.
    if (drop_oldest && n > r->cap)
    {
        src += (n - r->cap);
        n = r->cap;
    }

    if (!drop_oldest)
    {
        // Write only what fits.
        if (n > ring_space(r))
            n = ring_space(r);
    }
    else
    {
        // Make room by dropping oldest bytes if needed.
        size_t need = (n > ring_space(r)) ? (n - ring_space(r)) : 0;
        if (need > 0)
        {
            // advance tail by 'need' bytes (drop)
            r->tail = (r->tail + need) % r->cap;
            r->used -= need;
        }
    }

    // Now we have space for n bytes.
    size_t written = 0;
    while (written < n)
    {
        size_t chunk = r->cap - r->head; // till end
        size_t rem = n - written;
        if (chunk > rem)
            chunk = rem;

        // copy chunk
        for (size_t i = 0; i < chunk; i++)
        {
            r->buf[r->head + i] = src[written + i];
        }

        r->head = (r->head + chunk) % r->cap;
        r->used += chunk;
        written += chunk;
    }

    return written;
}

size_t ring_read(ring_t *r, uint8_t *dst, size_t n)
{
    if (!r || !dst || n == 0 || r->used == 0)
        return 0;

    if (n > r->used)
        n = r->used;

    size_t read = 0;
    
    while (read < n)
    {
        size_t chunk = r->cap - r->tail; // till end
        size_t rem = n - read;
        if (chunk > rem)
            chunk = rem;

        for (size_t i = 0; i < chunk; i++)
        {
            dst[read + i] = r->buf[r->tail + i];
        }

        r->tail = (r->tail + chunk) % r->cap;
        r->used -= chunk;
        read += chunk;
    }

    return read;
}
