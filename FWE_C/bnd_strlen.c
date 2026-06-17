#include "header.h"

size_t bounded_strlen(const char *s, size_t max_len)
{
    if(!s)
        return 0;

    size_t count = 0;

    while(*s != '\0')
    {
        count++;
    }

    if(count < max_len)
        return count;
    else   
        return max_len;

}