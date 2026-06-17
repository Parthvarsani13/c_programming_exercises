#include "header.h"

typedef struct {
    const uint8_t *buf;
    size_t len;
    size_t off;
} tlv_iter_t;

// Searches TLV list (IE blob) for target_id.
// If found, returns true and sets *out_len and *out_val (points into original buf).
// If not found, returns false and does not modify outputs.
bool find_ie(const uint8_t *buf, size_t len,
             uint8_t target_id,
             const uint8_t **out_val, uint8_t *out_len)
{
    if(!out_len || !out_val)
        return false;

    uint8_t offset = 0;
        
    while(offset < len)
    {
        size_t remaining = len - offset;
        if (remaining < 2)
            return false; // invalid/truncated TLV header

        uint8_t id   = buf[offset];
        uint8_t elen = buf[offset + 1];

        if ((size_t)elen > (remaining - 2))
            return false; // invalid/truncated payload

        if (id == target_id)
        {
            *out_len = elen;
            *out_val = &buf[offset + 2];
            return true;
        }

        offset += (size_t)2 + (size_t)elen;
    }

    return false;
}