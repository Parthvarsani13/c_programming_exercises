#include "header.h"

#define SET_BIT(num, bit) num |= (1u << bit)
#define CLEAR_BIT(num, bit) num &= ~(1u << bit)
#define TOGGLE_BIT(num, bit) num ^= (1u << bit)
#define READ_BIT(num, bit) ((num) & (1u << bit))
#define EXTRACT_BIT(num, bit) ((num >> bit) & 1u)

uint32_t set_bit_field(uint32_t num, uint8_t lo, uint8_t hi, uint32_t val)
{
    if (lo > 31 || hi > 31)
        return 0u;

    if (!num)
        return 0u;

    uint32_t mask = ((1u << hi - lo + 1) - 1) << lo;

    return (num & ~mask) | (val << lo);
}

uint8_t count_set_bit(uint32_t num)
{
    if (!num)
        return 0u;

    uint8_t counter = 0;

    while (num)
    {
        num &= (num - 1);
        counter++;
    }

    return counter;
}

bool is_pow_2(uint32_t num)
{
    if (num && !(num & (num - 1)))
        return true;

    return false;
}

uint32_t next_pow_2(uint32_t num)
{
    uint32_t count = 0;

    while (num)
    {
        num >>= 1;
        count++;
    }

    return (1u << count);
}

uint32_t rev_num(uint32_t num)
{
    if (!num)
        return 0u;

    uint32_t output = 0u;

    while (num)
    {
        output = output << 1;
        output |= (num & 1u);
        num = num >> 1;
    }

    return output;
}

typedef union node
{
    uint16_t reg;
    struct node
    {
        uint32_t mod : 2;
        uint32_t res : 1;
        uint32_t tx_pwr : 5;

        uint32_t irq_enable : 1;
        uint32_t channel : 7;
    };
} radio_ctrl_reg;

volatile radio_ctrl_reg *ptr = (volatile radio_ctrl_reg *)0x1234ABCD;

// memcpy

void *my_memcpy(const void *src, void *dest, size_t src_size)
{
    if (!src || !dest || !src_size)
        return NULL;

    const char *local_src = (const char *)src;
    char *local_dest = (char *)dest;

    if (local_src > local_dest)
    {
        for (size_t i = 0; i < src_size; i++)
        {
            local_dest[i] = local_src[i];
        }
    }
    else
    {
        for (size_t i = src_size - 1; i >= 0; i--)
        {
            local_dest[i] = local_src[i];
        }
    }

    return dest;
}

void *my_memset(void *ptr, size_t size, int val)
{
    if (ptr == NULL || size == 0)
        return NULL;

    int *iptr = (int *)ptr;

    for (size_t i = 0; i < size; i++)
    {
        iptr[i] = val;
    }

    return ptr;
}

#define BUF_SIZE 256

typedef struct node
{
    uint8_t buf[BUF_SIZE];

    volatile uint8_t head_ptr;
    volatile uint8_t tail_ptr;
} ring_buf;

void rb_init(ring_buf *rb)
{
    if(!rb)
        return ;

    rb->head_ptr = 0;
    rb->tail_ptr = 0;

    return ;
}

void rb_push(ring_buf *rb, uint8_t data)
{
    if(!rb)
        return ;

    if(rb->head_ptr + 1 == rb->tail_ptr)
        return ;

    rb->buf[rb->head_ptr] = data;
    // barrier
    rb->head_ptr = (rb->head_ptr + 1 ) & (BUF_SIZE - 1);

    return ;
}

typedef struct node 
{
    int data;
    struct node *next;
} node;

node *rev_list(node *head)
{
    if(head == NULL)
        return NULL;

    node *curr = head, *prev = NULL, *Next = NULL;

    while(curr)
    {
        Next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = Next;
    }

    return prev;
}