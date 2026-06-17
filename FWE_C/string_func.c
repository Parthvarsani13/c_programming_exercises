#include "header.h"

// swap 2 numbers

void swap_2_num(uint32_t *num_1, uint32_t *num2)
{
    // check validity
    if (num_1 == NULL || num2 == NULL)
    {
        return;
    }
    else
    {
        *num_1 ^= *num2;
        *num2 ^= *num_1;
        *num_1 ^= *num2;
    }

    return;
}

// check if int is pow_2

bool is_pow_2(uint32_t num)
{
    if (!(num & (num - 1)))
    {
        return true;
    }
    else
    {
        return false;
    }
}

// count of set bits

uint8_t set_bit_count(uint32_t num)
{

    uint32_t counter = 0;

    while (num)
    {
        counter++;
        num &= num - 1;
    }

    return counter;
}

uint32_t rev_num(uint32_t value)
{
    uint32_t output = 0u;

    while (value)
    {
        output <<= 1;
        output |= (value & 1u);
        value >>= 1;
    }

    return output;
}

// toggle the nth bit of an integer

uint32_t tog_nth_bit(uint32_t num, uint8_t nbit)
{
    nbit &= 31;

    num ^= (1u << nbit);

    return num;
}

// function to see if system is big/little endian

bool is_le(uint32_t num)
{
    if (*(uint8_t *)&num)
    {
        return true;
    }
    else
    {
        return false;
    }
}

uint32_t my_strlen(char *str)
{
    if (str == NULL)
    {
        return 0u;
    }

    uint32_t counter = 0;

    while (str)
    {
        counter++;
        str++;
    }

    return counter;
}

uint8_t pos_msb(uint32_t num)
{
    uint8_t counter = 1;

    if (num & 1u)
    {
        return counter;
    }
    else
    {
        counter++;
    }

    return counter;
}

uint32_t clear_bits(uint32_t num, uint8_t hi, uint8_t lo)
{
    return (num &= ~(((1u << (hi + lo - 1)) - 1) << hi));
}

typedef struct node
{
    int data;
    struct node *next;
} node;

node *rev_ll(node *head)
{
    if (head == NULL)
    {
        return NULL;
    }

    node *curr = head, *Next = NULL, *prev = NULL;

    while (curr)
    {
        Next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = Next;
    }

    return prev;
}

#define BUF_SIZE 8

typedef struct node
{
    uint8_t data[BUF_SIZE];

    volatile uint8_t head_ptr;
    volatile uint8_t tail_ptr;
} que;

void push_ops(que *q, uint8_t value)
{
    if (q->head_ptr + 1 == q->tail_ptr)
    {
        return;
    }
    else
    {
        q->data[q->head_ptr] = value;
        q->head_ptr = (q->head_ptr + 1) & (BUF_SIZE - 1);
    }

    return;
}

void pop(que *q, uint8_t *value)
{
    if (q->head_ptr == q->tail_ptr)
    {
        *value = NULL;
        return;
    }
    else
    {
        *value = q->data[q->tail_ptr];
        q->tail_ptr = (q->tail_ptr + 1) & (BUF_SIZE - 1);
        return;
    }
}

void peek(que *q, uint8_t *value)
{
    if (q->head_ptr == q->tail_ptr)
    {
        *value = NULL;
    }
    else
    {
        *value = q->data[q->head_ptr];
    }

    return;
}

uint32_t byte_swap(uint32_t num)
{
    uint32_t output = 0u;

    output |= ((num & 0x000000FF) << 24) |
              ((num & 0x0000FF00) << 8) |
              ((num & 0x00FF0000) >> 8) |
              ((num & 0xFF000000) >> 24);

    return output;
}

int opposite_sign(int a, int b)
{
    return (a ^ b < 0);
}

bool is_cycle_detected(node *head)
{
    if (head == NULL)
    {
        return false;
    }
    else
    {
        node *slow = head;
        node *fast = head;

        while (fast && fast->next)
        {
            slow = slow->next;
            fast = fast->next;

            if (slow == fast)
            {
                return true;
            }
        }
        return false;
    }
}

uint8_t set_bits(uint8_t num, uint8_t hi, uint8_t lo)
{
    num |= ((1u << (hi + lo - 1)) - 1) << hi;

    return num;
}

char *my_memcpy(const char *dst, char *src, size_t n_size)
{
    const char *local_dst = dst;
    char *local_src = src;

    if (dst == NULL || n_size == 0u)
    {
        return NULL;
    }
    else
    {
        while (n_size--)
        {
            *local_src++ = *local_dst++;
        }
    }

    return dst;
}

typedef struct node
{
    uint8_t fc[2];
    uint8_t sc[2];
    // likewise other fields
} mac_header;

void parse_header(const mac_header *m)
{
    uint16_t fc = m->fc[0] | m->fc[1] << 8;

    // likewise , handle little endina, while parsing.
}

void *my_memmove(void *dst, const void *src, size_t size)
{
    char *d = (char *)dst;
    const char *s = (const char *)src;

    if (size == 0u || d == NULL)
    {
        return NULL;
    }

    if (s > d)
    {
        for (size_t i = 0; i < size; i++)
        {
            d[i] = s[i];
        }
    }
    else
    {
        for (size_t i = size - 1; i >= 0; i--)
        {
            d[i] = s[i];
        }
    }

    return dst;
}

int my_atoi(const char *s)
{
    if (s == NULL)
    {
        return -1;
    }

    long output = 0;
    int sign = 1;

    while (*s == ' ')
    {
        s++;
    }

    if (*s == '+')
    {
        sign = 1;
    }
    else if (*s == '-')
    {
        sign = -1;
    }

    while (*s >= '0' && *s <= '9')
    {
        output = (*s * 10) + (*s - '0');

        if (sign * output >= INT32_MAX)
        {
            return INT_MAX;
        }
        else if (sign * output <= INT32_MIN)
        {
            return INT_MIN;
        }
    }

    return (int)(sign * output);
}

size_t safe_strcpy(char *dst, const char *src, size_t n)
{
    if (!n)
    {
        return my_strlen(src);
    }

    size_t i;
    for (i = 0; i < (n - 1) && src[i] != '\0'; i++)
    {
        dst[i] = src[i];
    }

    dst[i] = '\0';

    return i;
}

uint32_t rightmost_set_bit(uint32_t x)
{
    return x & (-x);
}

uint32_t extract_bit(uint32_t num, uint8_t lo, uint8_t hi)
{
    return (num >> lo) & ((1u << hi) - 1);

    // mask = ( (1u << hi) - 1) << lo;
    // x & ~mask
    // x|= (val << lo) & mask
}

uint32_t swap_bits(uint32_t num)
{
    uint32_t mask1 = 0xAAAAAAAA;
    uint32_t mask2 = 0x55555555;

    return ((num & mask1) << 1) | ((num & mask2) >> 1);
}

uint32_t single_ele(uint32_t *arr, size_t size)
{
    if (arr == NULL | size == 0)
    {
        return 0u;
    }

    uint32_t output = 0;

    for (size_t i = 0; i < size; i++)
    {
        output ^= arr[i];
    }

    return output;
}

void find_2_singles(int *arr, int size, int *a, int *b)
{
    if (arr == NULL | size == 0)
    {
        return;
    }

    int output = 0;

    for (size_t i = 0; i < size; i++)
    {
        output ^= arr[i];
    }

    // find right most set bit

    int xor = (output & (-output));

    for (size_t i = 0; i < size; i++)
    {
        if (arr[i] & xor)
        {
            *a ^= arr[i];
        }
        else
        {
            *b ^= arr[i];
        }
    }
}

bool is_same_nibble(uint8_t num)
{
    return !((num & 0xFF00) ^ (num & 0x00FF));
}

void delete_node(node *head, node *del)
{
    if (head == NULL || del == NULL)
    {
        return;
    }

    node *temp = head;

    while (temp->next->fc != del->data)
    {
        temp = temp->next;
    }

    temp->next = temp->next->next;
    free(temp->next);
}

typedef struct node
{
    int data;
    struct node *next;
} node;

node *del_dup(node *head)
{
    if (head == NULL)
    {
        return NULL;
    }
    else
    {
        node *temp = head;

        while (temp)
        {
            if (temp->data == temp->next->data)
            {
                temp->next = temp->next->next;
                free(temp->next);
            }

            temp = temp->next;
        }
    }

    return head;
}

node *find_nod(node *head)
{
    if (head == NULL)
    {
        return NULL;
    }
    else
    {
        node *slow = head;
        node *fast = head;

        while (fast && fast->next)
        {
            slow = slow->next;
            fast = fast->next->next;

            if (slow == fast)
            {
                break;
            }
        }

        slow = head;

        while (slow != fast)
        {
            slow = slow->next;
            fast = fast->next;
        }

        return slow;
    }
}

node *merge_ll(node *a, node *b)
{
    if (a == NULL)
        return b;

    if (b == NULL)
        return a;

    node *m = a, *n = b;

    node dummy = {};
    node *temp = &dummy.next;

    while (m && n)
    {
        if (m->data <= n->data)
        {
            temp = m;
            m = m->next;
        }
        else
        {
            temp = n;
            n = n->next;
        }
        temp = temp->next;
    }

    if (m == NULL)
    {
        temp->next = n;
    }
    else if (n == NULL)
    {
        temp->next = m;
    }

    return dummy.next;
}

node *remv_n_node(int n, node *head)
{
    if (head == NULL)
        return NULL;

    if (n <= 0)
    {
        return head;
    }

    node dummy = {0, head};
    node *slow = &dummy, *fast = &dummy;

    for (size_t i = 0; i < n; i++)
    {
        fast = fast->next;

        while (fast)
        {
            slow = slow->next;
            fast = fast->next;
        }
    }

    node *del = slow->next;

    slow->next = slow->next->next;
    free(del);

    return dummy.next;
}

char *my_strstr(const char *hay, char *needle)
{
    if (!needle)
    {
        return NULL;
    }

    size_t len = strlen(needle);

    for (; *hay; hay++)
    {
        if (*hay == *needle && memcmp(hay, needle, len) == 0)
        {
            return (char *)hay;
        }
    }

    return NULL;
}

