#include "header.h"

typedef struct {
    const uint8_t *buf;
    size_t len;
    size_t off;
} tlv_iter_t;

void tlv_iter_init(tlv_iter_t *it, const uint8_t *buf, size_t len)
{
    if(!it || !buf || !len)
        return;
    else
    {
        it->buf = buf;
        it->len = buf ? len : 0;
        it->off = 0;
    }
}

// Returns true if an element is produced.
// On success sets *id, *elen, *val.
// Must never read past end. Invalid TLV -> return false (stop).
bool tlv_iter_next(tlv_iter_t *it, uint8_t *id, uint8_t *elen, const uint8_t **val)
{
    if(!it || !it->buf || !id || !elen || !val)
    {
        return false;
    }

    // need atleast 2 byte
    uint8_t reminder = it->len - it->off;
    if(reminder < 2)
        return false;

    // if no more bytes left
    if(it->off >= it->len)
        return false;

    uint8_t tid = it->buf[it->off];
    uint8_t tlen = it->buf[it->off + 1];

    // read header , value should be of tlen value
    if((size_t)tlen > (reminder - 2))
        return false;

    *id = tid;
    *elen = tlen;
    *val = & (it->buf[it->off + 2]);

    // after reading it advance pointer to next id ele.
    it->off = (size_t)2 + (size_t)tlen;

    return true;

}