#include "header.h"

// logic is incomplete

typedef struct {
    const uint8_t *buf;
    size_t len;
    size_t off;
} tlv_iter_t;

// Removes the first TLV with id==target_id from buf in-place.
// buf_len is both input and output length.
// On success (removed): updates *buf_len and returns true.
// If not found: returns false (buf unchanged).
// If malformed TLV encountered: return false (buf may remain unchanged or stop early).
bool remove_ie(uint8_t *buf, size_t *buf_len, uint8_t target_id)
{
    if(!buf)
        return false;

    if(*buf_len == 0)
        return false;
        
    uint8_t offset = 0;
    uint8_t tlen = *buf_len;

    uint8_t remainder = tlen - offset;
    if(remainder < 2)
        return false;


    while(offset < tlen)
    {
        if(offset - tlen < 2)
            return false;

        int id = buf[offset];
        int len = buf[offset + 1];

        if(offset + 2 + len > tlen)
            return false;


        size_t tlv_total = 2 + len;

        if(id == target_id)
        {
            int tail_off = offset + 2 + buf[offset + 1];
            int tail_len = tlen - tail_off;

            for(int i = 0; i< tail_len; i++)
            {
                buf[offset + i] = buf[tail_off + i];
            }

            *buf_len -= tlv_total;
        }

        offset += tlv_total;
    }

    return true;
}