#include <stddef.h>

#define ARGUMENT_INVALID 1
#define DST_SIZE_ZERO 0

// Copies src into dst (NUL-terminating if dst_size > 0).
// Returns the length of src (not the number of bytes copied).
// Must NOT read past src's NUL terminator.
// Must behave correctly for dst_size == 0.
// No libc allowed (no strlen/strcpy/memcpy).
size_t strlcpy_safe(char *dst, const char *src, size_t dst_size)
{
    if (!dst)
    {
        return ARGUMENT_INVALID;
    }

    if (!src)
    {
        return ARGUMENT_INVALID;
    }

    size_t src_len = 0;

    while (src[src_len] != '\0')
    {
        src_len++;
    }

    if (dst_size == 0)
    {
        return src_len;
    }

    if (src < dst)
    {
        int i = 0;
        for (; i < dst_size && src != '\0'; i++)
        {
            dst[i] = src[i];
        }
        dst[i] = '\0';
    }
    else
    {
        int i = dst_size - 1;
        // overlapping case
        for (int i = dst_size - 1; i != 0 && src != '\0'; i--)
        {
            dst[i] = src[i];
        }
        dst[i] = '\0';
    }
}