#include "header.h"

// pairwise swap

void pair_swap(uint32_t *num)
{
    if (num == NULL)
    {
        return;
    }

    *num = ((((*num) & (0xAAAAAAAA)) >> 1) || (((*num) & (0x55555555)) << 1));

    return;
}

// 2 non-repeative number

void odd_2_num(uint32_t *arr, size_t arr_size, uint32_t *a, uint32_t *b)
{
    if (arr == NULL || a == NULL || b == NULL || !arr_size)
    {
        return;
    }

    uint32_t xor_num = 0;

    for (size_t i = 0; i < arr_size; i++)
    {
        xor_num ^= arr[i];
    }

    uint32_t isolated_bit = (xor_num) & (-xor_num);

    *a = 0;
    *b = 0;

    for (size_t i = 0; i < arr_size; i++)
    {
        if (arr[i] & isolated_bit)
        {
            *a ^= arr[i];
        }
        else
        {
            *b ^= arr[i];
        }
    }

    return;
}

// multiply by 7
// 8n - n = 7n

uint32_t *mul_by_7(uint32_t *num)
{
    return ((*num << 3) - (*num));
}

// if int is palindrome

bool is_int_palindorme(int num)
{
    int rev_num = 0;
    int carry = 0;

    while (num)
    {
        rev_num = (rev_num * 10) + carry;
        carry = num % 10;
        num = num / 10;
    }

    if ((rev_num - num) == 0)
        return true;
    else
        return false;
}

// position of rmb set

uint32_t pos_of_rm_set_bit(uint32_t a, uint32_t b)
{
    uint32_t xor_num = a ^ b;

    uint32_t pos = 1;

    while (xor_num)
    {
        if (xor_num & 1u)
        {
            return pos;
        }
        else
        {
            pos++;
        }
    }

    return pos;
}

// next pow_of_2

uint32_t next_pow_2(uint32_t num)
{
    if (num == 0)
    {
        return 1u;
    }

    // set all bits below the highest set bit

    num--;

    num |= num >> 1;
    num |= num >> 2;
    num |= num >> 4;
    num |= num >> 8;
    num |= num >> 16;

    return (num + 1);
}

// mem move

void *my_memmove(void *dest, void *src, size_t size)
{
    if (dest == NULL || src == NULL)
    {
        return NULL;
    }

    if (!size)
    {
        return dest;
    }

    uint8_t *d = (uint8_t *)dest;
    uint8_t *s = (uint8_t *)src;

    if (s > d)
    {
        for (size_t i = 0; i < size; i++)
        {
            d[i] = s[i];
        }
    }
    else
    {
        for (size_t i = size - 1; i >= 0; i++)
        {
            d[i] = s[i];
        }
    }

    return dest;
}

#define SIZEOF(type) (char *)((type *)0 + 1) - (char *)(type *)0

// container of now

// rev_an_arr

void rev_arr(uint32_t *arr, size_t arr_size)
{
    if (arr == NULL || !arr_size)
    {
        return;
    }

    uint8_t left = 0;
    uint8_t right = arr_size - 1;

    while (left < right)
    {
        uint32_t temp_num = arr[left];
        arr[left++] = arr[right];
        arr[right--] = temp_num;
    }

    return;
}

typedef int (*func_handler)(int, int);

int read_handler(int a, int b)
{
    return 0;
}

int write_handler(int a, int b)
{
    return 0;
}

func_handler arr[] = {read_handler, write_handler};

int main()
{
    int a = arr[1];
    int b = arr[2];

    return 0;
}

// double pointer - remove ele

typedef struct tesla
{
    int data;
    struct tesla *next;
} node;

node **remv_ele_from_linkedlist(node **head, int ele)
{
    if (head == NULL || *head == NULL)
    {
        return NULL;
    }

    node *local_head = *head;

    while (local_head)
    {
        if (local_head->data == ele)
        {
            node *temp = local_head;
            local_head = local_head->next;
            free(temp);

            return head;
            ;
        }
        local_head = local_head->next;
    }

    return head;
}

volatile uint32_t *num = (volatile uint32_t *)0x1234ABCD;

// find majority element

int majority(int *a, int n)
{
    int cand = a[0], cnt = 1;

    for (int i = 1; i < n; i++)
    {
        if (cnt == 0)
        {
            cand = a[i];
            cnt = 1;
        }
        else
            cnt += (a[i] == cand) ? 1 : -1;
    }
    return cand;
}

void reverse(int *arr, int left, int right)
{
    while (left < right)
    {
        int temp = arr[left];
        arr[left++] = arr[right];
        arr[right--] = temp;
    }

    return;
}

void rotate_arr_by_k(int *arr, int size, int k)
{
    if (arr == NULL)
    {
        return;
    }

    k &= (size - 1);

    reverse(arr, 0, size - 1);

    reverse(arr, 0, k - 1);
    reverse(arr, k, size - 1);

    return;
}

int max_subarray(int *arr, int num)
{
    if (arr == NULL)
    {
        return -1;
    }

    int best = arr[0];

    int cur = arr[0];

    for (int i = 0; i < num - 1; i++)
    {
        cur = (arr[i] > cur + arr[i]) ? arr[i] : cur + arr[i];

        best = (cur > best) ? cur : best;
    }

    return best;
}

void two_sum(int *a, int n, int target, int *i, int *j)
{
    *i = 0;
    *j = n - 1;
    while (*i < *j)
    {
        int s =
            a[*i] + a[*j];
        if (s == target)
            return;
        else if (s < target)
            (*i)++;
        else
            (*j)--;
    }
    *i = *j = -1;
}

// merge linked list

node *merge_sorted_linkedlist(node *a, node *b)
{
    if (a == NULL)
    {
        return b;
    }

    if (b == NULL)
    {
        return a;
    }

    if (a == NULL && b == NULL)
    {
        return NULL;
    }

    node dummy = {0, NULL};
    node *temp = &dummy.next;

    while (a && b)
    {
        if (a->data <= b->data)
        {
            temp->next = a;
            a = a->next;
        }
        else
        {
            temp->next = b;
            b = b->next;
        }

        temp = temp->next;
    }

    if (a == NULL)
    {
        temp->next = b;
    }

    if (b == NULL)
    {
        temp->next = a;
    }

    return &dummy.next;
}

bool is_linkedlist_palindrome(node *head)
{
    if (head == NULL)
    {
        return NULL;
    }

    if (head->next == NULL)
    {
        return true;
    }

    node *curr = head;
    node *prev = NULL, *Next = NULL;

    while (curr)
    {
        Next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = Next;
    }

    // prev is rev head now

    node *temp = head;

    while (prev)
    {
        if (prev->data != temp->data)
        {
            return false;
        }

        prev = prev->next;
    }

    return true;
}

char *my_itoa(int n, char *buf)
{
    char tmp[12];
    int i = 0, neg = 0;

    if (n == 0)
    {
        buf[0] = '0';
        buf[1] = 0;
        return buf;
    }

    if (n < 0)
    {
        neg = 1;
        n = -n;
    }

    while (n)
    {
        tmp[i++] = '0' + (n % 10);
        n /= 10;
    }

    if (neg)
        tmp[i++] = '-';

    int j = 0;

    while (i > 0)
        buf[j++] = tmp[--i];

    buf[j] = 0;

    return buf;
}

int is_balanced(const char *s)
{
    char stk[256];
    int top = 0;

    for (; *s; s++)
    {
        if (*s == '(' || *s == '[' || *s == '{')
            stk[top++] = *s;
        else
        {
            if (top == 0)
                return 0;
            char c = stk[--top];
            if ((*s == ')' && c != '(') || (*s == ']' && c != '[') || (*s == '}' && c != '{'))
                return 0;
        }
    }

    return top == 0;
}

bool is_anagram(const char *a, const char *b)
{
    if (a == NULL || b == NULL)
    {
        return false;
    }

    char freq[26] = {0};

    while (a)
    {
        freq[*a]++;
        a++;
    }

    while (b)
    {
        freq[*b]--;
        b++;
    }

    for (size_t i = 0; i < 26; i++)
    {
        if (freq[i] != 0)
        {
            return false;
        }
    }

    return true;
}

typedef struct
{
    pthread_mutex_t m;
    pthread_cond_t c;
    int count;
} sem_t2;

void sem_wait2(sem_t2 *s)
{
    pthread_mutex_lock(&s->m);

    while (s->count == 0)
        pthread_cond_wait(&s->c, &s->m);

    s->count--;
    pthread_mutex_unlock(&s->m);
}

void sem_post2(sem_t2 *s)
{
    pthread_mutex_lock(&s->m);

    s->count++;

    pthread_cond_signal(&s->c);
    pthread_mutex_unlock(&s->m);
}

int find_peak(int *a, int n)
{
    int lo = 0, hi = n - 1;

    while (lo < hi)
    {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < a[mid + 1])
            lo = mid + 1;
        else
            hi = mid;
    }

    return lo;
}

typedef enum
{
    ST_INIT,
    ST_START,
    ST_STOP,
    ST_RETRY,
    ST_END,

    ST_MAX
} state_t;

typedef enum
{
    EV_1,
    EV_2,
    EV_3,
    EV_4,
    EV_5,

    EV_MAX
} evt_t;

void func(state_t *st, evt_t *ev)
{
    if (st == NULL || ev == NULL)
    {
        return;
    }
}

bool is_little_endian(void)
{
    int num = 1;

    if (*(char *)&num)
    {
        return true;
    }
    else
    {
        return false;
    }
}

volatile uint8_t rbuf[256];

volatile uint8_t rhead = 0, rtail = 0;

#define UART_DR *(volatile uint8_t *)0xDEADBEEF

void uart_isr(void)
{                            /* runs in IRQ context */
    rbuf[rhead++] = UART_DR; /* head written only by ISR */
}

int rb_read(uint8_t *out)
{ /* runs in thread context */
    if (rtail == rhead)
        return -1; /* empty */

    *out = rbuf[rtail++]; /* tail written only by reader */

    return 0;
}

volatile uint32_t ticks = 0;

void Systick_handle(void)
{
    ticks++;
}

void sleep_ms(uint32_t number)
{
    uint32_t end = ticks + number;

    while (ticks < end)
    {
        // do nothing
        __WFI();
    }
}

void remove_cycle(node **head)
{
    if (*head == NULL || head == NULL)
    {
        return;
    }

    node *slow = *head, *fast = *head;

    node *temp = NULL;

    while (fast && fast->next)
    {

        if (slow == fast)
        {
            slow = head;
            break;
        }

        slow = slow->next;
        fast = fast->next->next;
    }

    while (slow->next != fast->next)
    {
        slow = slow->next;
        fast = fast->next;
    }

    fast->next = NULL;
    return;
}

struct sensor
{
    int data;
    float val;
} sensors[8];

void func(void)
{
    struct sensor *str_ptr = &sensors[0];
}

#pragma once

// guard to prevent double inclusion

void rev_string(char *str)
{
    if (str == NULL)
    {
        return;
    }

    char *end = str;

    while (end)
    {
        end++;
    }

    end--;

    char *st = str;

    while (st < end)
    {
        char c = *st;
        *st = *end;
        *end = c;

        st++;
        end--;
    }
}

size_t my_strlen(char *str)
{
    if (str == NULL)
    {
        return 0u;
    }

    size_t counter = 0;

    while (*str != '\0')
    {
        counter++;
        str++;
    }

    return counter;
}

char *my_strcpy(char *dst, const char *src)
{
    if (src == NULL)
    {
        return dst;
    }

    char *d = dst;

    while (*d++ = *src)
        ;

    return dst;
}

bool is_pow_of_2(uint32_t num)
{
    if (num && (!(num & (num - 1))))
    {
        return true;
    }

    return false;
}

size_t count_set_bits(uint32_t num)
{
    size_t counter = 0;

    while (num)
    {
        num &= (num - 1);
        counter++;
    }

    return counter;
}

void swap_number(uint32_t *a, uint32_t *b)
{
    if (a == NULL || b == NULL)
    {
        return;
    }

    *a ^= *b;
    *b ^= *a;
    *a ^= *b;

    return;
}

// single repeating ele

uint32_t odd_one_out(uint32_t *arr, size_t arr_size)
{
    if (arr == NULL || !arr_size)
    {
        return 0u;
    }

    uint32_t result = 0;

    for (size_t i = 0; i < arr_size; i++)
    {
        result ^= arr[i];
    }

    return result;
}

#define container_of(ptr, type, member) (char *)((type *)ptr - offsetof(type, member))

int my_atoi(const char *str)
{
    if (str == NULL)
    {
        return -1;
    }

    int sign = 0;
    int ret_val = 0;

    while (*str == ' ')
        str++;

    if (*str == '-' || *str == '+')
    {
        if (*str == '-')
            sign = -1;
    }

    str++;

    while ((*str >= '0') && (*str <= '9'))
    {
        ret_val += (ret_val * 10) + (*str - '0');
        if (sign * ret_val > INT32_MAX)
            return INT32_MAX;
        if (sign * ret_val < INT32_MIN)
            return INT32_MIN;

        str++;
    }

    return (int)(sign * ret_val);
}

typedef struct dummy
{
    int data;
    struct dummy *next;
} dum;

void insert_head(node **head, int data1)
{
    if (*head == NULL || head == NULL)
    {
        return;
    }

    dum *temp = (dum *)malloc(sizeof(dum));
    if (temp == NULL)
        return;

    temp->data = data1;
    temp->next = *head;

    *head = temp;

    return;
}

void delete_ele(dum **head, int val)
{
    if (*head == NULL || head == NULL)
    {
        return;
    }

    dum *temp = *head;

    while (temp->next->data != val)
    {
        temp = temp->next;
    }

    dum *del = temp->next;
    temp->next = del->next;
    free(del);

    return;
}

#define MAX_SIZE 16

typedef struct ring_buf
{
    uint8_t arr[MAX_SIZE];

    volatile uint8_t head_ptr;
    volatile uint8_t tail_ptr;

    volatile uint8_t count;
} rb_t;

// and rest is the same

// state machine prep

typedef enum
{
    ST_IDLE,
    ST_RUNNING,
    ST_BLOCKED,
    ST_ERROR,

    ST_MAX
} state_t;

typedef enum
{
    EV_START,
    EV_STOP,
    EV_FAULT,

    EV_MAX
} event_t;

typedef state_t (*handler_fn)(void);

state_t idle_start(void)
{
    return ST_RUNNING;
}

state_t idle_stop(void)
{
    return ST_BLOCKED;
}

state_t idle_fault(void)
{
    return ST_ERROR;
}

state_t no_op(void)
{
    return ST_IDLE;
}

handler_fn table[ST_MAX][EV_MAX] = {
    [ST_IDLE] = {idle_start, no_op, no_op},
    [ST_RUNNING] = {no_op, idle_stop, idle_fault},
};

state_t dispatch(state_t cur, event_t ev)
{
    return table[cur][ev];
}

void sem_2(sem_t *s)
{
    pthread_mutex_lock(&s);

    while (s)
        ;
    if (s == NULL)
        pthread_cond_signal(&s);

    pthread_mutex_unlock(&s);
}

typedef struct
{
    int buf[16];
    int in, out, count;

    pthread_mutex_t m;
    pthread_cond_t not_full, not_empty;

} bounded_buf_t;

void bb_put(bounded_buf_t *b, int val)
{
    pthread_mutex_lock(&b->m);
    while (b->count == 16)
        pthread_cond_wait(&b->not_full, &b->m);

    b->buf[b->in] = val;
    b->in = (b->in + 1) % 16;
    b->count++;

    pthread_cond_signal(&b->not_empty);
    pthread_mutex_unlock(&b->m);
}

int bb_get(bounded_buf_t *b)
{
    pthread_mutex_lock(&b->m);
    while (b->count == 0)
        pthread_cond_wait(&b->not_empty, &b->m);

    int val = b->buf[b->out];
    b->out = (b->out + 1) % 16;
    b->count--;

    pthread_cond_signal(&b->not_full);
    pthread_mutex_unlock(&b->m);

    return val;
}

char *my_strcat(void *dest, const void *src, size_t dst_size)
{
    if (dest == NULL || !dst_size)
    {
        return NULL;
    }

    if (src == NULL)
    {
        return dest;
    }

    char *d = (char *)dest;
    const char *s = (char *)src;

    while (d)
    {
        d++;
    }

    size_t i = 0;

    for (i; (i < (dst_size - 1)) && (*d != '\0'); i++)
    {
        d[i] = s[i];
    }

    for (i; i < dst_size; i++)
    {
        d[i] = '\0';
    }

    return (char *)dest;
}

typedef struct tesla_mode
{
    /* data */
    int data;
    struct tesla_mode *next;
} queue;

queue *push_front(queue *q, int value)
{

    queue *new_node = (queue *)malloc(sizeof(queue));

    if (new_node == NULL)
    {
        return NULL;
    }

    new_node->data = value;
    new_node->next = NULL;

    if (q == NULL)
    {
        q = new_node;
    }
    else
    {
        new_node->next = q;
        q = new_node;
    }

    return q;
}

queue *push_back(queue *q, int val)
{
    queue *new_node = (queue *)malloc(sizeof(queue));
    if (new_node == NULL)
    {
        return NULL;
    }

    new_node->data = val;
    new_node->next = NULL;

    if (q == NULL)
    {
        q = new_node;
    }
    else
    {
        queue *temp = q;

        while (temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = new_node;
    }

    return q;
}

typedef struct mac_header
{
    /* data */

    uint8_t version;
    uint8_t type;
    uint8_t flag;
    uint16_t payload_len;

    uint8_t *payload;
    uint16_t checksum;
} mh_t;

bool parse_header_raw_data(mh_t *mc, const void *buf, size_t buf_len)
{
    if (mc == NULL)
    {
        return false;
    }

    if (buf == NULL || !buf_len)
    {
        return false;
    }

    const uint8_t *local_buf = (const uint8_t *)buf;
    mc->version = local_buf[0];
    mc->type = local_buf[1];
    mc->flag = local_buf[2];
    mc->payload_len = (((uint16_t)local_buf[3] << 0) | ((uint16_t)local_buf[4] << 8));

    // likewise parsing is done
}

void my_memcpy(void *dst, const void *src, size_t n)
{
    if (!dst || !n)
    {
        return;
    }

    if (!src)
    {
        return;
    }

    uint8_t *local_d = (uint8_t *)dst;
    const uint8_t *local_s = (const uint8_t *)src;

    uintptr_t *prefix_ptr = local_d;
    uint32_t prefix_ptr_id = (*prefix_ptr & 3);

    prefix_ptr_id = (prefix_ptr_id > n) ? prefix_ptr_id : n;

    for (size_t i = 0; i < prefix_ptr_id; i++)
    {
        local_d[i] = local_s[i];
    }

    local_d++;
    local_s++;

    *prefix_ptr = &local_d;

    uint32_t no_of_words = ((n - prefix_ptr_id) / 4);

    uint32_t *new_d = (uint32_t *)local_d;
    uint32_t *new_s = (uint32_t *)local_s;

    for (size_t i = 0; i < no_of_words; i++)
    {
        new_d[i] = new_s[i];
    }

    local_d += (4 * no_of_words);
    local_s += (4 * no_of_words);

    uint32_t suffix = (n - prefix_ptr_id - (4 * no_of_words));

    for (size_t i = 0; i < suffix; i++)
    {
        local_d[i] = local_s[i];
    }

    return;
}

uint32_t bit_isolate(uint32_t reg, uint8_t bit_pos)
{
    bit_pos &= 31;

    return ((reg >> bit_pos) & 1u);
}

typedef struct node
{
    int data;
    struct node *next;
} node;

node *delete_kth_from_last(node **head, int k)
{
    if (*head == NULL || head == NULL)
    {
        return NULL;
    }

    node *slow = *head;
    node *fast = *head;

    while (k--)
    {
        fast = fast->next;
    }

    while (fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next;
    }

    node *del = slow->next;
    slow->next = slow->next->next;

    free(del);

    return *head;
}

uint32_t field_extract(uint32_t reg, uint8_t pos, uint8_t width)
{
    pos &= 31;

    uint32_t mask = ((1u << width) - 1) << pos;

    return (reg & mask) >> pos;
}

typedef struct
{
    uint8_t proto_ver;  /* 2 bits, [1:0] */
    uint8_t frame_type; /* 2 bits, [3:2] */
    uint8_t subtype;    /* 4 bits, [7:4] */
    uint8_t to_ds;      /* 1 bit, [8] */
    uint8_t from_ds;    /* 1 bit, [9] */
} FrameControl;

uint16_t fc_pack(const FrameControl *fc)
{
    if (fc == NULL)
        return 0u;

    uint16_t return_val = 0u;

    return_val |= (fc->proto_ver & (0x3)) << 0;
    return_val |= (fc->frame_type & 0x3) << 2;

    return return_val;
}

void fc_unpack(uint16_t raw, FrameControl *fc)
{
    if (fc == NULL)
    {
        return;
    }

    fc->proto_ver = (raw & 0x3);
    fc->frame_type = (raw >> 2) & 0x3;
    fc->subtype = (raw >> 4) & 0xF;
}

void *malloc_aligned(size_t size, size_t alignment)
{
    if (alignment < sizeof(void *))
        alignment = sizeof(void *);

    if (!size)
        return 0;

    if (alignment & (alignment - 1) != 0)
        return false;

    size_t extra = (alignment - 1) + sizeof(void *); // padding and for header
    uint8_t *raw = (uint8_t *)malloc(size + extra);

    if (!raw)
        return NULL;

    uintptr_t p = (uintptr_t)raw + sizeof(void *);
    uintptr_t aligned = (uintptr_t)(p + (alignment - 1)) & ~(uintptr_t)(alignment - 1);

    ((void **)aligned)[-1] = raw;

    return (void *)aligned;
}

typedef struct node
{
    int data;
    struct node *next;
} node;

typedef struct ms
{
    node *top;
} stack_t;

