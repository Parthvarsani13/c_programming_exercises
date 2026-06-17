#include "header.h"

// Finds first vendor IE with matching OUI (3 bytes) and vendor_type (1 byte).
// On success: sets *out_val to start of vendor data AFTER (OUI+type),
// sets *out_len to remaining vendor data length, returns true.
// If invalid TLV encountered: return false.
bool find_vendor_ie(const uint8_t *buf, size_t len,
                    const uint8_t oui[3], uint8_t vendor_type,
                    const uint8_t **out_val, uint8_t *out_len)
{
    uint8_t offset = 0;

    if(!buf || !out_len || !out_val || !oui || !vendor_type)
        return false;

    uint8_t vlen = 0;

    while(offset < len)
    {

        size_t remaining = len - offset;
        if(remaining < 2)
            false;

        uint8_t vid = buf[offset + 0];
        uint8_t elen = buf[offset + 1];

        if ( (size_t)elen > (remaining - 2) )
            return false;

        const uint8_t *payload  = &buf[offset + 2];

        if(vid == 221)
        {
            if(elen >= 4)
            {
                if(payload[0] == oui[0] &&
                payload[1] == oui[1] &&
                payload[2] == oui[2] &&
                payload[3] == vendor_type)
                {
                    *out_len = payload + 4;
                    *out_val = (uint8_t)(elen - 4);
                }
            }
        }
        offset += (size_t)2 + (size_t)elen;
    }
}