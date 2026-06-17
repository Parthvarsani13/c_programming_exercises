#include "header.h"

// count set bits
uint8_t cnt_st_bits(uint32_t num)
{
    uint8_t counter = 0;

    while (num)
    {
        counter++;
        num &= (num - 1);
    }

    return counter;
}

// reverse bits
uint32_t rev_num(uint32_t num)
{
    uint32_t output = 0;

    for (size_t i = 0; i < 32; i++)
    {
        output = output << 1;
        output |= (num & 1u);
        num = num >> 1;
    }

    return output;
}

// if pow of 2
bool is_pow_2(uint32_t num)
{
    if (num && !(num & (num - 1)))
    {
        return true;
    }
    else
    {
        return false;
    }
}

// find singel number (one time)
uint32_t single_time_1_ele(uint32_t *arr, size_t nums)
{
    uint32_t xor_op_num = 0;

    for (size_t i = 0; i < nums; i++)
    {
        xor_op_num ^= arr[i];
    }

    return xor_op_num;
}

// get the bit
uint8_t get_bit(uint32_t num, uint8_t bit_index)
{
    bit_index &= 31;

    uint8_t output = 0u;

    output |= ((num >> bit_index) & 1u);

    return output;
}

// set the bit
void set_the_bit(uint32_t *num, uint8_t bit_index)
{
    *num |= (1u << bit_index);
}

// clear the bit
void clear_the_bit(uint32_t *num, uint8_t bit_index)
{
    *num &= ~(1u << bit_index);
}

// toggle the bit
void toggle_the_bit(uint32_t *num, uint8_t bit_index)
{
    *num ^= (1u << bit_index);
}

// swap 2 numbers
void swap_num(uint32_t *num_1, uint32_t *num_2)
{
    *num_1 ^= *num_2;
    *num_2 ^= *num_1;
    *num_1 ^= *num_2;
}

// 0 to n - find missing num
uint32_t missing_num(uint32_t *arr, size_t num_size)
{
    if (arr == NULL)
    {
        return 0u;
    }

    uint32_t result = 0u;

    for (size_t i = 0; i <= num_size; i++)
    {
        result ^= (uint32_t)i;
    }

    for (size_t i = 0; i < num_size; i++)
    {
        result ^= arr[i];
    }

    return result;
}

// hamming distance = distance bw 2 numbers (a & b)
uint8_t hamming_distance(uint32_t num_a, uint32_t num_b)
{
    return cnt_st_bits(num_a ^ num_b);
}

// if 2 nums have diff sign
bool is_opp(int a, int b)
{
    if (a ^ b < 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

// find the dup num in arr
uint32_t dup_num(uint32_t *arr, size_t arr_size)
{
    for (size_t i = 0; i < arr_size; i++)
    {
        if (!(arr[i] ^ arr[i + 1]))
        {
            return arr[i];
        }
    }

    return 0u;
}

// anding of range of bits (5 & 6 & 7 , take this as example)
uint32_t range_bitwise_and(uint32_t left, uint32_t right)
{
    uint32_t shift = 0;

    while (left != right)
    {
        left >>= 1;
        right >>= 1;
        shift++;
    }

    return left << shift;
}

// sum of 2 integers with out +
int add_no_plus(int a, int b)
{
    while (b != a)
    {
        int carry = (int)(a & b) << 1;
        a ^= b;
        b = (int)carry;
    }

    return a;
}

// gray code for index i (n-bit)
uint32_t gray_code(uint32_t i)
{
    return i ^ (i >> 1);
}

void decode_xored_arr(uint32_t *encoded, uint32_t *arr, size_t n, uint32_t first)
{
    arr[0] = first;

    for (size_t i = 0; i < n - 1; i++)
    {
        arr[i + 1] = encoded[i] ^ arr[i];
    }
}

// counting bits
void counting_bits(uint32_t n, uint8_t *ans)
{
    ans[0] = 0;

    for (uint32_t i = 1; i <= n; i++)
    {
        ans[i] = ans[i >> 1] + (i & 1u);
    }
}

uint32_t min_flips(uint32_t a, uint32_t b, uint32_t c)
{
    uint32_t flips = 0;

    for (uint8_t i = 0; i < 32; i++)
    {
        uint8_t bit_a = (a >> i) & 1u;
        uint8_t bit_b = (b >> i) & 1u;
        uint8_t bit_c = (c >> i) & 1u;

        if (bit_c == 1)
        {
            flips += (bit_a == 0 && bit_b == 0) ? 1u : 0u;
        }
        else
        {
            flips += bit_a + bit_b; // each set bit needs a flip
        }
    }

    return flips;
}

// rev a linked list

typedef struct node
{
    uint32_t data;
    struct node *next;
} node;

node *rev_ll(node *head)
{
    if (head == NULL)
    {
        return NULL;
    }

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

// middle of ll

node *mid_of_ll(node *head)
{
    if (head == NULL)
    {
        return NULL;
    }

    node *fast = head, *slow = head;

    while (fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;
}

// detect cycle
node *detect_cycle(node *head)
{
    if (head == NULL)
    {
        return NULL;
    }

    node *slow = head, *fast = head;
    while (slow != fast)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
        {
            return slow;
        }
    }

    return NULL;
}

// find the start fo cycle
node *start_detect_cycle(node *head)
{
    if (head == NULL)
    {
        return NULL;
    }

    node *slow = head, *fast = head;
    node *temp = NULL;

    while (slow != fast)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
        {
            slow = head;

            while (slow != fast)
            {
                slow = slow->next;
                fast = fast->next;
            }
            return slow;
        }
    }

    return NULL;
}

// 2 merge linked list
node *merge_2_ll(node *a, node *b)
{
    if (a == NULL)
        return b;

    if (b == NULL)
        return a;

    node temp = {0, NULL};

    node *dummy = &temp.next;

    while (a && b)
    {
        if (a->data <= b->data)
        {
            dummy = a;
            a = a->next;
        }
        else
        {
            dummy = b;
            b = b->next;
        }
        dummy = dummy->next;
    }

    if (a == NULL)
        dummy->next = b;
    if (b == NULL)
        dummy->next = a;

    return temp.next;
}

// remove nth from end

node *rmv_n_th(node *head, uint32_t k)
{
    if (head == NULL)
    {
        return NULL;
    }

    node *slow = head;
    node *fast = head;

    for (size_t i = 0; i < k; i++)
    {
        fast = fast->next;
    }

    while (fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next;
    }

    node *del = slow->next;

    slow->next = del->next;
    free(del);

    return head;
}

uint32_t my_strlen(const char *src)
{
    uint32_t counter = 0;
    while (*src)
    {
        counter++;
    }

    return counter;
}

// strcpy

void my_strcpy(const char *src, char *dst)
{

    if (src == NULL && dst == NULL)
        return;

    while (*dst++ = *src++)
        ;

    return;
}

// rev a string

void my_strrev(char *str)
{
    if (str == NULL)
        return;

    char *left = str;
    char *right = str;

    while (*right != '\0')
        right++;

    right--; // pointing to last ele now

    while (left <= right)
    {
        char temp = *left;
        *left = *right;
        *right = temp;

        left++;
        right--;
    }
}

// my asci to int

int my_atoi(const char *str)
{
    if (str == NULL)
    {
        return 0;
    }

    while (*str == ' ')
    {
        str++;
    }

    int sign = 1;
    if (*str == '-')
    {
        sign = -1;
    }
    else if (*str == '+')
    {
        sign = 1;
    }

    str++;

    int result = 0;

    while (*str >= '0' && *str <= '9')
    {
        int digit = *str - '0';

        if (result > (INT32_MAX - digit) / 10)
        {
            return (sign == 1) ? INT32_MAX : INT32_MIN;
        }

        result += (result * 10) + digit;

        str++;
    }

    return (sign * result);
}

char *my_strstr(const char *haystack, const char *needle)
{
    if (*needle == '\0')
        return (char *)haystack;

    for (; *haystack; haystack++)
    {
        const char *h = haystack;
        const char *n = needle;

        while ((*h == *n) && *n != '\0')
        {
            h++;
            n++;
        }

        if (*n == '\0')
            return (char *)haystack;
    }

    return NULL;
}

#define BUF_SIZE    8

typedef struct node
{
    uint32_t arr[BUF_SIZE];

    volatile uint32_t count;
    volatile uint32_t head_ptr;
    volatile uint32_t tail_ptr;
} queue;

bool q_push(queue *q, uint32_t data)
{
    if(q == NULL)
        return false;

    if(q->count == BUF_SIZE)
        return false;

    q->arr[q->head_ptr] = data;
    q->head_ptr = (q->head_ptr + 1) & (BUF_SIZE - 1);
    q->count++;

    return true;
}

