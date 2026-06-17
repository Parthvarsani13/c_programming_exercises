#include "header.h"


typedef enum
{
    SM_OK = 0,
    SM_NULL,
    SM_OVERFLOW
} safe_mem_status_t;

safe_mem_status_t safe_memcpy(void *dst, size_t dst_len,
                        const void *src, size_t src_len,
                        size_t n)
{
    if(!dst)
        return SM_NULL;

    if(!src)
        return SM_NULL;

    if(n > dst_len)
        return SM_OVERFLOW;

    if(n > src_len)
        return SM_OVERFLOW;

    if(n == 0)
        return SM_OK;


    if(dst > src && dst < src + n)
    {
        for(int i = n; i-- > 0; )
            ((unsigned char*)dst)[i] = ((unsigned char*)src)[i];
    }
    else
    {
        for(int i = 0; i < n; i++)
            ((unsigned char*)dst)[i] = ((unsigned char*)src)[i];
    }

    return SM_OK;  
    
}