#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define MAX_STA 16

typedef struct
{
    uint8_t mac[6];
    uint32_t retries;
    bool in_use;
} sta_retry_t;

static inline bool rd_le16_safe(const uint8_t *buf, size_t len, size_t off, uint16_t *out)
{
    if (!buf || !out)
        return false;
    if (off + 2 > len)
        return false;
    *out = (uint16_t)buf[off] | ((uint16_t)buf[off + 1] << 8);
    return true;
}

static inline bool mac_eq(const uint8_t a[6], const uint8_t b[6])
{
    for (int i = 0; i < 6; i++)
    {
        if (a[i] != b[i])
            return false;
    }
    return true;
}

static inline void mac_copy(uint8_t dst[6], const uint8_t src[6])
{
    for (int i = 0; i < 6; i++)
        dst[i] = src[i];
}

// Find existing STA entry or allocate a new one.
// Returns index in table, or -1 if table full.
static int sta_find_or_add(sta_retry_t table[MAX_STA], const uint8_t mac[6])
{
    int free_idx = -1;

    for (int i = 0; i < MAX_STA; i++)
    {
        if (table[i].in_use)
        {
            if (mac_eq(table[i].mac, mac))
                return i;
        }
        else if (free_idx < 0)
        {
            free_idx = i;
        }
    }

    if (free_idx >= 0)
    {
        table[free_idx].in_use = true;
        table[free_idx].retries = 0;
        mac_copy(table[free_idx].mac, mac);
    }
    return free_idx; // -1 if full
}

bool count_retries_per_sta(const uint8_t *buf, size_t len, sta_retry_t table[MAX_STA])
{
    if (!buf || !table)
        return false;
    if (len % 8 != 0)
        return false;

    for (size_t off = 0; off < len; off += 8)
    {
        uint16_t fc = 0;
        if (!rd_le16_safe(buf, len, off + 0, &fc))
            return false;

        bool retry = ((fc >> 11) & 1u) != 0;
        if (!retry)
            continue;

        const uint8_t *ta = &buf[off + 2]; // addr2
        int idx = sta_find_or_add(table, ta);
        if (idx >= 0)
        {
            table[idx].retries++;
        }
        // else: table full, ignore this STA
    }

    return true;
}
