#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

static inline bool rd_le16_safe(const uint8_t *buf, size_t len, size_t off, uint16_t *out)
{
    if (!buf || !out)
        return false;
    if (off + 2 > len)
        return false; // safer form
    *out = ((uint16_t)buf[off] << 0) | ((uint16_t)buf[off + 1] << 8);
    return true;
}

bool wifi_fc_parse(const uint8_t *buf, size_t len,
                   uint8_t *type, uint8_t *subtype,
                   bool *to_ds, bool *from_ds, bool *retry)
{
    if (!buf || !type || !subtype || !to_ds || !from_ds || !retry)
        return false;

    uint16_t fc = 0;
    if (!rd_le16_safe(buf, len, 0, &fc))
        return false;

    *type = (uint8_t)((fc >> 2) & 0x3u);
    *subtype = (uint8_t)((fc >> 4) & 0xFu);
    *to_ds = ((fc >> 8) & 0x1u) != 0;
    *from_ds = ((fc >> 9) & 0x1u) != 0;
    *retry = ((fc >> 11) & 0x1u) != 0;

    return true;
}

bool wifi_qos_tid(const uint8_t *buf, size_t len, uint8_t *tid)
{
    if (!buf || !tid)
        return false;

    uint8_t type = 0, subtype = 0;
    bool to_ds = false, from_ds = false, retry = false;

    if (!wifi_fc_parse(buf, len, &type, &subtype, &to_ds, &from_ds, &retry))
        return false;

    // QoS Data frames: Type=2 (Data), Subtype in [8..15]
    if (type != 2u || subtype < 8u || subtype > 15u)
        return false;

    // Need at least 24-byte header + 2-byte QoS Control
    uint16_t qc = 0;
    if (!rd_le16_safe(buf, len, 24, &qc))
        return false;

    *tid = (uint8_t)(qc & 0x0Fu); // bits 0..3
    return true;
}

uint32_t hexstr_to_uint(const char *str)
{
    if (str == NULL)
        return 1;

    if (str[0] != '0' || str[1] != 'x' || str[1] != 'X')
        return 2;

    str += 2;

    size_t hex_digits = 0;

    while (*str)
    {
        hex_digits++;
        str++;
    }

    if (hex_digits < 3 && hex_digits > 8)
        return 3;

    const char *temp = str;
    temp += 2;

    uint32_t sum = 0;

    uint32_t output = 0;

    while (*temp)
    {
        char c = *temp;
        if (c >= '0' && c <= '9')
            sum += c - '0';

        else if (c >= 'A' && c <= 'Z')
            sum += c - 'a' + 10;

        else if (c >= 'a' && c <= 'z')
            sum += c - 'A' + 10;

        else
            return 4;

        output = (output << 4) | sum;

        temp++;
    }

    return output;
}