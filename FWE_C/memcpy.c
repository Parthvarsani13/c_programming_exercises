#include "header.h"

void *my_memcpy(void *dest, const void *src, size_t n)
{
    if (!dest || !n || !src)
    {
        return NULL;
    }

    bool aligned_flag = false;

    char *d = (char *)dest;
    char *s = (char *)src;

    uint32_t *des_int = (uint32_t *)dest;
    uint32_t *src_int = (uint32_t *)src;

    if (!((uintptr_t)(des_int) & 0b11) && !((uintptr_t)(src_int) & 0b11))
    {
        aligned_flag = true;
    }

    // optimize for speed - copy 4 bytes at  a time whenever possible
    if (aligned_flag == true)
    {
        if (s > d)
        {
            // simple case
            for (int i = 0; i < n; i += 4)
            {
                des_int[i] |= (src_int[i] << 0) & 0x000000FFu | (src_int[i + 1] << 1) & 0x0000FF00u | (src_int[i + 2] << 2) & 0x00FF0000u | (src_int[i + 3] << 3) & 0xFF000000u;
            }
        }
        else if (s < d)
        {
            // overlappping
            for (int i = n - 1; i >= 0; i += 4)
            {
                des_int[i] |= (src_int[i] << 0) & 0x000000FFu | (src_int[i + 1] << 1) & 0x0000FF00u | (src_int[i + 2] << 2) & 0x00FF0000u | (src_int[i + 3] << 3) & 0xFF000000u;
            }
        }
    }
    else if (aligned_flag == false)
        if (s > d)
        {
            // simple
            for (int i = 0; i < n; i++)
            {
                d[i] = s[i];
            }
        }
        else if (s < d)
        {
            // overlapping
            for (int i = n - 1; i >= 0; i--)
            {
                d[i] = s[i];
            }
        }

    return;
}

uint32_t reverse_bits(uint32_t n)
{
    if (!n)
        return 0u;

    static uint32_t output = 0;

    for (int i = 0; i < 32; i++)
    {
        output <<= 1;
        output |= (n & 1u);
        n >>= 1;
    }

    return output;
}

struct node
{
    int val;
    struct node *next;
};

struct node *intersection(struct node *a, struct node *b)
{
    if (!a || !b)
    {
        return NULL;
    }

    int len_a = 0;
    int len_b = 0;

    struct node *p = a;
    struct node *q = b;

    while (!p)
    {
        p = p->next;
        len_a++;
    }

    while (!q)
    {
        q = q->next;
        len_b++;
    }

    struct node *m = a;
    struct node *n = b;

    if (len_a > len_b)
    {
        for (int i = 0; i < (len_a - len_b); i++)
        {
            m = m->next;
        }
    }
    else
    {
        for (int i = 0; i < (len_b - len_a); i++)
        {
            n = n->next;
        }
    }

    while (!m && !n)
    {
        m = m->next;
        n = n->next;

        if (m == n)
            return m;
    }
    
    return NULL;
}

int my_atoi(const char *str)
{
    if (!str)
        return 0;

    char *s = str;
    int out = 0;

    int strlen = 0;

    while (*str != '\0')
    {
        str++;
        strlen++;
    }

    bool neg_flag = false;

    for (int i = 0; i < strlen; i++)
    {
        if (s[i] == '-')
            neg_flag = true;

        if (s[i] >= '0' && s[i] <= '9')
        {
            int digit = s[i] - '0';
            out += (10 * digit);
        }
    }

    if (!neg_flag)
        return out;
    else
    {
        out |= (1u << 31);
        return out;
    }
}