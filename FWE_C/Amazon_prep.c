#include "header.h"

// array

void rev_array(uint32_t *arr, size_t arr_size)
{
    if (!arr || !arr_size)
        return;

    for (size_t i = 0; i < arr_size / 2; i++)
    {
        uint32_t temp = arr[i];
        arr[i] = arr[arr_size - i - 1];
        arr[arr_size - i - 1] = temp;
    }

    return;
}

void min_max_arr(uint32_t *arr, size_t arr_size, uint32_t *min, uint32_t *max)
{
    if (!arr || !min || !max || !arr_size)
        return;

    uint32_t local_min = arr[0];
    uint32_t local_max = arr[0];

    for (size_t i = 1; i < arr_size; i++)
    {
        local_min = arr[i] < local_min ? arr[i] : local_min;
        local_max = arr[i] > local_max ? arr[i] : local_max;
    }

    *min = local_min;
    *max = local_max;

    return;
}

void two_sum(uint32_t *arr, size_t arr_size, uint32_t target, uint32_t *a, uint32_t *b)
{
    if (!arr || !arr_size || !a || !b)
        return;

    for (size_t i = 0; i < arr_size - 1; i++)
    {
        for (size_t j = i + 1; j < arr_size; j++)
        {
            if (arr[i] + arr[j] == target)
            {
                *a = arr[i];
                *b = arr[i + 1];

                return;
            }
        }
    }
    return;
}

void mov_zeros(uint32_t *arr, size_t arr_size)
{
    if (!arr || !arr_size)
        return;

    size_t write = 0;

    for (size_t i = 0; i < arr_size; i++)
    {
        if (arr[i])
            arr[write++] = arr[i];
    }

    for (size_t j = write; j < arr_size; j++)
        arr[j] = 0;

    return;
}

void rev_2(uint32_t *arr, size_t l, size_t r)
{
    if (!arr)
        return;

    for (size_t i = l; i < r; i++)
    {
        uint32_t temp = arr[i];
        arr[i] = arr[l + r - i - 1];
        arr[l + r - i - 1] = temp;
    }

    return;
}

void rotate_by_k(uint32_t *arr, size_t arr_size, uint8_t k)
{
    if (!arr || !arr_size)
        return;

    if (!k)
        return;

    rev_2(arr, 0, arr_size);
    rev_2(arr, 0, k);
    rev_2(arr, k, arr_size);

    return;
}

uint32_t find_dup(uint32_t *arr, size_t arr_size)
{
    uint32_t output = 0;

    for (size_t i = 0; i < arr_size; i++)
    {
        output ^= arr[i];
    }
    return output;
}

void merged_arr(uint32_t *a, uint32_t *b, size_t m, size_t n)
{
    if (!a || !b)
        return;

    size_t k = m + n - 1;
    size_t i = m - 1;
    size_t j = n - 1;

    while (i && j)
    {
        a[k--] = (a[i] >= b[j]) ? a[i--] : b[j--];
    }

    while (j >= 0)
        a[k--] = b[j--];

    return;
}

uint32_t missing_num(uint32_t *arr, size_t arr_size)
{
    uint32_t output = 0;

    for (size_t i = 0; i < arr_size; i++)
        output ^= arr[i];

    for (size_t i = 1; i <= arr_size + 1; i++)
        output ^= arr[i];

    return output;
}

void rmv_dup(uint32_t *arr, size_t arr_size)
{
    if (!arr || !arr_size)
        return;

    size_t write = 0;

    for (size_t i = 0; i < arr_size; i++)
    {
        if (arr[i] != arr[i + 1])
            arr[write++] = arr[i];
    }

    return;
}

// linked-list

typedef struct node
{
    uint32_t data;
    struct node *next;
} node;

node *rev_ll(node *head)
{
    if (head == NULL)
        return NULL;

    node *prev = NULL, *Next = NULL, *curr = head;

    while (curr)
    {
        Next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = Next;
    }

    return prev;
}

bool is_cycle(node *head)
{
    if (head == NULL)
        return false;

    node *slow = head, *fast = head;

    while (fast->next && fast)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
            return true;
    }

    return false;
}

node *find_middle(node *head)
{
    if (head == NULL)
        return NULL;

    node *slow = head, *fast = head;

    while (fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;
}

void remove_nth_node(node *head, uint8_t k)
{
    if (head == NULL)
        return;

    node dummy = {0, head}, *lead = &dummy, *trail = &dummy;

    for (int i = 0; i <= k; i++)
        lead = lead->next; /* N+1 steps */

    while (lead)
    {
        lead = lead->next;
        trail = trail->next;
    }
    node *del = trail->next;
    trail->next = trail->next->next;
    free(del);
    return dummy.next;
}

node *intersection(node *a, node *b)
{
    if (!a || !b)
        return NULL;

    while (a != b)
    {
        a = a->next;
        b = b->next;
    }

    return a;
}

node *add_2_ll(node *a, node *b)
{
    node dummy;

    node *temp = &dummy.next;

    int carry = 0;

    while (a || b || carry)
    {
        int s = carry;
        if (a)
        {
            s += a->data;
            a = a->next;
        }
        if (b)
        {
            s += b->data;
            b = b->next;
        }

        carry = s / 10;
        temp->next = new_node(s % 10);
        temp = temp->next;
    }

    return dummy.next;
}

bool is_ll_palindrome(node *head)
{
    if (head == NULL)
        return false;

    node *temp = head;

    node *curr = head, *Next = NULL, *prev = NULL;

    while (curr != NULL)
    {
        Next = curr->next;
        curr->next = prev;

        prev = curr;
        curr = Next;
    }

    // prev is new head

    while (temp)
    {
        if (temp->data != prev->data)
            return false;
    }

    return true;
}

uint8_t set_bits(uint32_t num)
{
    uint8_t counter = 0;

    while (!(num & (num - 1)))
    {
        counter++;
    }

    return counter;
}

uint32_t get_bit(uint32_t num, uint8_t bit)
{
    return (num >> bit) & 1u;
}

uint32_t set_bit(uint32_t num, uint8_t bit)
{
    return ((num | (1u << bit)));
}

uint32_t clear_bit(uint32_t num, uint8_t bit)
{
    return ((num & ~(1u << bit)));
}

uint32_t toggle_bit(uint32_t num, uint8_t bit)
{
    return ((num ^ (1u << bit)));
}

uint32_t rev_num(uint32_t num)
{
    uint32_t output = 0;

    while (num)
    {
        output <<= 1;
        output |= (num & 1u);
        num >>= 1;
    }

    return output;
}

bool is_pow_2(uint32_t num)
{
    if (num & !(num & (num - 1)))
        return true;

    return false;
}

uint32_t next_pow_2(uint32_t num)
{
    if (num == 0)
        return 1;

    num--;

    num |= num >> 1;
    num |= num >> 2;
    num |= num >> 4;
    num |= num >> 8;
    num |= num >> 16;

    return (num + 1);
}

uint32_t xor_num(uint32_t x, uint32_t y)
{
    x ^= y;
    y ^= x;
    x ^= y;

    return 0;
}

int single_num(int *a, int n)
{
    if (a == NULL || n == 0)
        return 0;

    int out = 0;

    for (size_t i = 0; i < n; i++)
    {
        out ^= a[i];
    }

    return out;
}

uint32_t parity(uint32_t num)
{

    num ^= num >> 16;
    num ^= num >> 8;
    num ^= num >> 4;
    num ^= num >> 2;
    num ^= num >> 1;

    return (num & 1u);
}

uint32_t clear_rmsb(uint32_t num)
{
    if (num == 0)
        return 0;

    return (num & (num - 1));
}

bool is_le(uint32_t num)
{
    if (*(uint8_t *)&num)
        return true;

    return false;
}

uint32_t bit_swap(uint32_t num)
{
    if (num == 0u)
        return 0u;

    return (((num & 0x000000FF) << 24) |
            ((num & 0x0000FF00) << 8) |
            ((num & 0x00FF0000) >> 8) |
            ((num & 0xFF000000) >> 24));
}

uint8_t hamming_ddis(uint32_t a, uint32_t b)
{
    uint32_t toggled = a ^ b;

    uint8_t counter = 0;

    while (toggled)
    {
        counter++;
        toggled &= toggled - 1;
    }

    return counter;
}

#define IS_ALIGNED(addr, align) \
    (((uintptr_t)(addr) & ((align) - 1)) == 0)

#define ALIGN_UP(x, align) \
    (((uintptr_t)(x) + (align) - 1) & ~((uintptr_t)((align) - 1)))

#define ALIGN_DOWN(x, align) \
    ((uintptr_t)(x) & ~((uintptr_t)((align) - 1)))

uint32_t bin_to_gray(uint32_t num)
{
    return (num ^ (num >> 1));
}

uint32_t rotate_left(uint32_t num, uint8_t nbits)
{
    if (num == 0u)
        return 0u;

    nbits &= 31;

    return ((num << nbits) | (num >> (32 - nbits)));

    // rotate_right

    // return ((num >> nbits) | (num << (32 - nbits)));
}

size_t my_strlen(const char *s)
{
    if (s == NULL)
        return 0;

    size_t strlen = 0;

    while (s != NULL)
    {
        s++;
        strlen++;
    }

    return strlen;
}

int mystr_cmp(const char *str, const char *ch)
{
    while (*str && (*str == *ch))
    {
        str++;
        ch++;
    }

    return (unsigned char)*str - (unsigned char)*ch;
}

char *mystr_chr(const char *str, const char *ch)
{
    while (str)
    {
        if ((*str == *ch))
        {
            return (char *)str;
            str++;
        }
    }

    return (ch == '\0') ? (char *)str : NULL;
}

char *str_cpy(const char *src, char *dst)
{
    char *local_d = dst;
    const char *local_s = src;

    while ((*dst++ = *src++))
        ;

    return dst;
}

void safe_strncpy(char *dst, const char *src, size_t sz)
{
    if (!sz)
        return;
    strncpy(dst, src, sz - 1);
    dst[sz - 1] = '\0';
}

void *my_memmove(void *dst, const void *src, size_t n)
{
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;

    if (s > d)
    {
        while (n--)
            *d++ = *s++;
    }
    else if (d > s)
    {
        d += n;
        s += n;
        while (n--)
            *--d = *--s;
    }
    return dst;
}

char *strstr(const char *src, const char *ch)
{
    if (src == NULL)
        return NULL;

    while (src)
    {
        if (*src != *ch)
        {
            src++;
        }

        char *tmp = src;

        while (*src++ == *ch++)
            ;

        if (!*ch)
            return tmp;
    }

    return NULL;
}

void rev_str(char *str)
{
    if (str == NULL)
        return;

    char *lo = str;

    char *temp = str;

    size_t counter = 0;

    while (temp)
    {
        temp++;
        counter++;
    }

    temp--;

    char *hi = temp;

    while (lo < hi)
    {
        char *t = lo;
        *lo = *hi;
        *hi = *t;

        lo++;
        hi--;
    }
}

bool is_palindrome(const char *s)
{

    if (s == NULL)
        return false;

    int lo = 0, hi = strlen(s) - 1;

    while (lo < hi)
    {
        while (lo < hi && !isalnum((unsigned char)s[lo]))
            lo++;
        while (lo < hi && !isalnum((unsigned char)s[hi]))
            hi--;
        if (tolower((unsigned char)s[lo]) !=
            tolower((unsigned char)s[hi]))
            return false;
        lo++;
        hi--;
    }

    return true;
}

char *my_strtok(char *str, const char *delim, char **saveptr)
{
    if (str)
        *saveptr = str;
    if (!*saveptr)
        return NULL;

    while (**saveptr && strchr(delim, **saveptr))
        (*saveptr)++;
    if (!**saveptr)
        return NULL;
    char *token = *saveptr;

    while (**saveptr && !strchr(delim, **saveptr))
        (*saveptr)++;
    if (**saveptr)
        *(*saveptr)++ = '\0';
    return token;
}

int count_words(const char *s)
{
    if (s == NULL)
    {
        return -1;
    }

    int count = 0, in_word = 0;

    while (*s)
    {
        if (*s == ' ' || *s == '\t' || *s == '\n')
        {
            in_word = 0;
        }
        else if (!in_word)
        {
            in_word = 1;
            count++;
        }
        s++;
    }
    return count;
}
