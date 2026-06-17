#include "header.h"

typedef struct {
    uint8_t protocol;   // 2 bits
    uint8_t type;       // 2 bits
    uint8_t subtype;    // 4 bits
    bool to_ds;
    bool from_ds;
    bool more_frag;
    bool retry;
    bool pwr_mgmt;
    bool more_data;
    bool protected_frame;
    bool order;
} fc_t;

// hdr points to the start of the 802.11 MAC header (little-endian FC on the wire)
fc_t parse_frame_control(const uint8_t hdr[2])
{
    uint16_t fc = ((uint16_t)hdr[0]) | ((uint16_t)hdr[1] << 8) ;
    
    fc_t out = {0};

    out.protocol =  (uint8_t)((fc >> 0) & 0x03);
    out.type = (uint8_t)((fc >> 2) & 0x03); 
    out.subtype = (uint8_t)((fc >> 4) & 0x0F);

    out.to_ds = ((fc >> 8) & 0x1) ? 1 : 0;

    out.from_ds         = ((fc >> 9)  & 0x1) != 0;
    out.more_frag       = ((fc >> 10) & 0x1) != 0;
    out.retry           = ((fc >> 11) & 0x1) != 0;
    out.pwr_mgmt        = ((fc >> 12) & 0x1) != 0;
    out.more_data       = ((fc >> 13) & 0x1) != 0;
    out.protected_frame = ((fc >> 14) & 0x1) != 0;
    out.order           = ((fc >> 15) & 0x1) != 0;

    return out;

}

// buf is a list of IEs: [id][len][len bytes]...
// Find SSID IE (id=0). If found, copy into dst as a C string.
// - dst_len includes space for null terminator.
// - If SSID length >= dst_len, truncate safely.
// Return true if SSID found and dst written, else false.
bool extract_ssid(const uint8_t *buf, size_t len, char *dst, size_t dst_len)
{
    if(!buf || !dst || !dst_len)
    {
        return false;
    }

    uint8_t offset = 0;

    while(offset < len)
    {
        uint8_t tid = buf[offset];
        uint8_t tlen = buf[offset + 1];

        offset += 2;

        if(offset + tlen > len)
        {
            return false;
        }

        if(tid == 0)
        {
            // SSID IE
            size_t n = (dst_len > 0) ? dst_len - 1 : 0; // howmuch len is remained
            if( (size_t)tlen < n)
            {
                n = (size_t)n; // truncate
            }

            if(n > 0)
                memcpy(dst, &buf[offset], n);
            dst[n] = '\0';

            return true;

        }

        offset += (size_t)tlen;
    }
    return false;
}