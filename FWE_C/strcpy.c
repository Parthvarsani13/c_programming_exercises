#include "header.h"

size_t strlcpy_like(char *dst, size_t dst_len, const char *src)
{
    if (!dst)
        return NULL;

    if (!src)
        src = "";

    size_t src_len = 0;

    while (src[src_len] != '\0')
    {
        src_len++;
    }

    if(dst_len == 0 || !dst)
        return src_len;

    size_t i = 0;

    for (i = 0; i < dst_len && *src != '\0'; i++)
    {
        ((unsigned char *)dst)[i] = ((unsigned char *)src)[i];
    }

    dst[i] = '\0';

    return src_len;
}