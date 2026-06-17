#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

// Appends TLV [id][vlen][vbytes...] to buf.
// *buf_len is current length; buf_cap is total capacity.
// On success: updates *buf_len and returns true.
// Return false on bad params or insufficient space.
bool append_ie(uint8_t *buf, size_t *buf_len, size_t buf_cap,
               uint8_t id, const uint8_t *vbytes, uint8_t vlen)
{
    
}