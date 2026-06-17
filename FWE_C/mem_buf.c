#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* =========================
 * A) Memory / buffer primitives
 * ========================= */

// 1) bounds + return bytes copied (copies up to min(n, dst_len))
size_t memcpy_safe(void *dst, size_t dst_len, const void *src, size_t n)
{
    if (!dst)
        return 0;

    if (!src)
        return 0;

    if (dst_len <= 0)
        return 0;

    if (n == 0)
        return 0;

    char *d = (char *)dst;
    char *s = (char *)src;

    if (n <= dst_len)
    {
        int i = 0;
        for (; i < n; i++)
        {
            d[i] = s[i];
        }
        d[i] = '\0';

        return n;
    }
    else
    {
        return 0;
    }
}

// 2) overlap-correct move; returns bytes moved
size_t memmove_safe(void *dst, size_t dst_len, const void *src, size_t n)
{
    if (!dst || !src)
        return 0;

    if (n > dst_len)
        return 1;

    char *d = (char *)dst;
    char *s = (char *)src;

    if (s < d)
    {
        // overlapping
        int i = n - 1;

        for (; i > 0; i--)
        {
            d[i] = s[i];
        }
        // d[i] = '\0';
    }
    else if (s == d)
        return 0;
    else
    {
        // non-overlapping
        int i = 0;

        for (; i < n; i++)
        {
            d[i] = s[i];
        }
        // d[i] = '\0';
    }

    return n;
}

// 3) set up to min(n, dst_len) bytes; returns bytes set
size_t memset_safe(void *dst, size_t dst_len, int val, size_t n)
{
    if (!dst  || !dst_len)
        return 0;

    if (n == 0)
        return 0;

    uint8_t *d = dst;

    size_t cpy_byte = (n >= dst_len) ? dst_len : n;

    for (int i = 0; i < cpy_byte; i++)
    {
        d[i] = (uint8_t)val;
    }

    return cpy_byte;
}

// 4) compare up to n bytes if both buffers have >= n bytes; false if OOB
bool memcmp_safe(const void *a, size_t a_len, const void *b, size_t b_len,
                 size_t n, int *out_cmp)
{
    if (!a || !b || !out_cmp)
        return false;

    if (a_len != b_len)
        return false;

    if (a_len < n || b_len < n)
        return false;

    char *src = (char *)a;
    char *dst = (char *)b;

    for (int i = 0; i < n; i++)
    {
        if (src[i] != dst[i])
        {
            *out_cmp = (int)src[i] - (int)dst[i];
            return false;
        }
    }
    *out_cmp = 0;
    return true;
}

// 5) find byte in buf[0..len); returns pointer within buf or NULL
const uint8_t *find_byte(const uint8_t *buf, size_t len, uint8_t byte)
{
    if (!buf)
        return NULL;

    if (!len)
        return NULL;

    int i = 0;

    while (len--)
    {
        if (buf[i] == byte)
            return buf[i];
        i++;
    }
    return NULL;
}

/* =========================
 * B) String length / copy / concat
 * ========================= */

// 6) bounded scan for '\0' within max; returns length (max if not found)
size_t strlen_safe(const char *s, size_t max)
{
    if (!s || max == 0)
        return 0;

    size_t count = 0;

    while (count < max)
    {
        if (*s == '\0')
        {
            return count;
        }
        s++;
        count++;
    }
    return max;
}

// 7) same as above (alias-style), keeps both since interviewers ask both
size_t strnlen_safe(const char *s, size_t max)
{
    if (!s)
        return 0;

    size_t count = 0;
    while (*s != '\0' && count <= max)
    {
        count++;
        s++;
    }

    return count;
}

// 8) copy src into dst; always NUL-terminate if dst_len>0; true on success
bool strcpy_safe(char *dst, size_t dst_len, const char *src)
{
    if (!dst || !src || !dst_len)
        return false;

    char *d = dst;
    char *s = (char *)src;

    int i = 0;

    if (dst_len > 0)
    {
        for (; i < dst_len - 1 && s[i] != '\0'; i++)
        {
            d[i] = s[i];
        }
        d[i] = '\0';
    }

    return (s[i] == '\0');
}

// 9) copy up to n chars from src; always NUL-terminate if dst_len>0
bool strncpy_safe(char *dst, size_t dst_len, const char *src, size_t n)
{
    if (!dst || !src || !dst_len)
        return false;

    char *d = dst;
    char *s = (char *)src;

    int i = 0;
    for (; i < n - 1 && s[i] != '\0'; i++)
    {
        d[i] = s[i];
    }

    d[i] = '\0';

    if (i < n && s[i] != '\0' && i >= dst_len - 1)
        return false;

    return true;
}

// 10) BSD-style: copies up to dst_len-1, NUL-terminates; returns strlen(src)
size_t strlcpy_safe(char *dst, const char *src, size_t dst_len)
{
    if (!dst || !dst_len)
        return 0;

    if (!src)
        return 0;

    size_t i = 0;

    for (; i < dst_len - 1 && src[i] != '\0'; i++)
    {
        dst[i] = src[i];
    }

    dst[i] = '\0';

    size_t src_len = 0;

    while (src[src_len] != '\0')
        src_len++;

    return src_len;
}

// 11) append src to dst within dst_len; always NUL-terminate if dst_len>0
bool strcat_safe(char *dst, size_t dst_len, const char *src)
{
    if (!src)
        return false;

    if (!dst || !dst_len)
        return false;

    while (*dst != '\0' && dst_len--)
    {
        dst++;
    }

    if (!dst_len)
        return false;

    while (dst_len-- && *src != '\0')
    {
        *dst++ = *src++;
    }

    if (!dst_len && *src != '\0')
        return false;

    return true;
}

// 12) BSD-style: returns initial_len + strlen(src); appends if space
size_t strlcat_safe(char *dst, const char *src, size_t dst_len)
{
    if (!src)
        return 0;

    if (!dst && !dst_len)
        return 0;

    size_t counter_len = 0;
    while (*dst != '\0' && dst_len--)
    {
        dst++;
        counter_len++;
    }

    if (!dst_len)
        return counter_len;

    while (*src != '\0' && dst_len--)
    {
        *dst++ = *src++;
        counter_len++;
    }

    return counter_len;
}

// 13) compare two C strings safely (NULL handled by contract you define)
int strcmp_safe(const char *a, const char *b)
{
    if(!a || !b)
        return NULL;
}

// 14) compare up to n chars safely
int strncmp_safe(const char *a, const char *b, size_t n);

/* =========================
 * C) Search / tokenize / pattern
 * ========================= */

// 15) find first occurrence of c; returns pointer or NULL
const char *strchr_safe(const char *s, char c);

// 16) find last occurrence of c; returns pointer or NULL
const char *strrchr_safe(const char *s, char c);

// 17) find needle in haystack; returns pointer or NULL
const char *strstr_safe(const char *haystack, const char *needle);

// 18) true if s begins with prefix
bool starts_with(const char *s, const char *prefix);

// 19) true if s ends with suffix
bool ends_with(const char *s, const char *suffix);

// 20) split at first delim; returns true if found; outputs are pointers into s
bool split_once(char *s, char delim, char **out_left, char **out_right);

/* =========================
 * D) Character helpers (no ctype)
 * ========================= */

// 21) basic helpers
bool is_digit(char c)
{
    if (c >= '0' && c <= '9')
        return true;
    else
        return false;
}

bool is_hex(char c)
{
    if ((c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f'))
        return true;
    else
        return false;
}

char to_lower(char c)
{
    return (c | 32);
}

char to_upper(char c)
{
    return (c - 32);
}

// 22) convert hex char to 0..15; false if invalid
bool hex_val(char c, uint8_t *out)
{
    if (!out)
        return false;

    char b = to_upper(c);

    if (is_hex(b))
    {
        *out = b - 'A' + 10;
        return true;
    }
    else
        return false;
}

/* =========================
 * E) Numeric parsing / formatting
 * ========================= */

// 23) parse unsigned decimal; overflow-safe; false on invalid/overflow
bool parse_u32_dec(const char *s, uint32_t *out);

// 24) parse signed decimal; overflow-safe; false on invalid/overflow
bool parse_i32_dec(const char *s, int32_t *out);

// 25) parse unsigned hex; optional 0x/0X prefix; false on invalid/overflow
bool parse_u32_hex(const char *s, uint32_t *out);

// 26) format unsigned decimal into outbuf; always NUL-term if outlen>0
bool u32_to_dec(char *outbuf, size_t outlen, uint32_t value);

// 27) format unsigned hex into outbuf; uppercase optional; NUL-term if outlen>0
bool u32_to_hex(char *outbuf, size_t outlen, uint32_t value, bool uppercase);

// 28) parse MAC "aa:bb:cc:dd:ee:ff" into mac[6]
bool parse_mac(const char *s, uint8_t mac[6]);

// 29) parse IPv4 "A.B.C.D" into a 32-bit value (choose host or network order)
bool parse_ipv4(const char *s, uint32_t *out);

/* =========================
 * F) Bit/field utilities
 * ========================= */

// 30) bit ops
bool test_bit_u32(uint32_t x, uint8_t bit)
{
    return ((x >> bit) & 1u);
}

uint32_t set_bit_u32(uint32_t x, uint8_t bit)
{
    return ((x |= 1u << bit));
}

uint32_t clear_bit_u32(uint32_t x, uint8_t bit)
{
    return ((x &= ~(1u << bit)));
}

// 31) extract width bits starting at lo (LSB=0). false if invalid args.
bool get_bits_u32(uint32_t x, uint8_t lo, uint8_t width, uint32_t *out)
{
}

// 32) endian-safe reads/writes with bounds checks
bool rd_le16_safe(const uint8_t *buf, size_t len, size_t off, uint16_t *out);
bool rd_le32_safe(const uint8_t *buf, size_t len, size_t off, uint32_t *out);
bool rd_be16_safe(const uint8_t *buf, size_t len, size_t off, uint16_t *out);
bool rd_be32_safe(const uint8_t *buf, size_t len, size_t off, uint32_t *out);

bool wr_le16_safe(uint8_t *buf, size_t len, size_t off, uint16_t val);
bool wr_le32_safe(uint8_t *buf, size_t len, size_t off, uint32_t val);
bool wr_be16_safe(uint8_t *buf, size_t len, size_t off, uint16_t val);
bool wr_be32_safe(uint8_t *buf, size_t len, size_t off, uint32_t val);

/* =========================
 * G) TLV/IE parsing helpers
 * ========================= */

typedef struct
{
    const uint8_t *buf;
    size_t len;
    size_t off;
} tlv_iter_t;

// 33) iterator
void tlv_iter_init(tlv_iter_t *it, const uint8_t *buf, size_t len);
bool tlv_iter_next(tlv_iter_t *it, uint8_t *id, uint8_t *elen, const uint8_t **val);

// 34) IE finders
bool find_ie(const uint8_t *buf, size_t len, uint8_t target_id,
             const uint8_t **out_val, uint8_t *out_len);

bool find_vendor_ie(const uint8_t *buf, size_t len,
                    const uint8_t oui[3], uint8_t vendor_type,
                    const uint8_t **out_val, uint8_t *out_len);

// 35) extract SSID (you already did)
bool extract_ssid(const uint8_t *buf, size_t len, char *dst, size_t dst_len);

// 36) validate/skip unknown TLVs; returns true if the TLV blob is well-formed
bool skip_unknown_tlvs(const uint8_t *buf, size_t len, size_t *out_end_off);
