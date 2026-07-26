#include "header.h"

void func(void)
{

    int a = 10;
    int *p = &a;
    printf("%d\n", *p); // 10

    int **d = &p;
    printf("%d\n", **d); // 10

    return;
}

#define BASE_ADDR 0x60001234ul

typedef struct reg
{
    volatile uint32_t CTRL;
    volatile uint32_t STATUS;
    volatile uint32_t DR;
} reg_map;

#define PERIPHERAL *((reg_map *)BASE_ADDR)

void ennable_module(void)
{
    PERIPHERAL->CTRL |= 1u << 3;
}

#define BUF_SIZ 8

typedef struct node
{
    int data[BUF_SIZ];

    volatile uint32_t head_ptr;
    volatile uint32_t tail_ptr;
} my_q;

void push(my_q *q, int data)
{
    if (q->head_ptr + 1 == q->tail_ptr)
    {
        return;
    }

    q->data[q->head_ptr] = data;
    q->head_ptr = (q->head_ptr + 1) & (BUF_SIZ - 1);

    return;
}

void main(void)
{
    uint32_t num = 0x1234abcdU;

    uint8_t *ptr = (uint8_t *)&num;

    printf("%d\n", *ptr); // should be 0xcd
}

#define BASE_ADDR 0xABCD1234u

typedef struct
{
    volatile uint16_t ctrl : 2;
    volatile uint16_t data : 8;
} reg_map;

#define PERIPH ((reg_map *)BASE_ADDR)

void type(void)
{
    PERIPH->data |= 1u << 3;
}

#pragma pack(1)
typedef struct custom
{
    char i;
    int data;
} cu;
#pragma pack()

// now size will become 5 bytes only then 8(with padding)

uintptr_t addr = (uintptr_t)p;

void *q = (void *)addr;