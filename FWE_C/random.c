#include "header.h"

// power of 2

bool is_pow_2(uint32_t n)
{
    return !(n && (n & (n - 1)));
}

// count set bits

size_t cnt_set_bits(uint32_t num)
{
    size_t counter = 0;

    while (num)
    {
        num &= num - 1;
        counter++;
    }
    return counter;
}

// set/clear/toggle/get bit

uint32_t set_bit(uint32_t num, uint8_t bit_num, uint8_t index)
{
    bit_num &= 31;

    if (index == 1)
        return ((1u << bit_num) | num);
    else if (index == 2)
        return (num & ~(1u << bit_num));
    else if (index == 3)
        return (num ^ (1u << bit_num));
    else
        return ((num >> bit_num) & 1u);
}

// extract a bit field from reg

#define EXT_BIT(n, w, p) ((n >> p) & ((1u << (w)) - 1))

// set 7:4 now
void set_affn(volatile uint32_t *reg, uint8_t val)
{
    if (reg == NULL)
        return;

    uint32_t local_val = *reg;

    local_val |= (val << 4) & 0XF0;
}

// detect endianness

bool is_le(uint32_t num)
{
    return (*(uint8_t *)&num == 1);
}

uint16_t byte_swap(uint16_t num)
{
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    return num;
#else
    return ((num << 8) | (num >> 8));
#endif
}

void xord_swap(uint32_t *a, uint32_t *b)
{
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

int single_odd_one_out(int *arr, int size)
{
    if (arr == NULL || size <= 0)
        return -1;

    int return_val = 0;

    for (size_t i = 0; i < size; i++)
    {
        return_val ^= arr[i];
    }

    return return_val;
}

uint32_t rev_bits(uint32_t num)
{
    uint32_t result = 0;

    for (size_t i = 0; i < 32; i++)
    {
        result &= (num & 1u);
        result <<= 1;
        num >>= 1;
    }

    return num;
}

typedef struct
{
    uint8_t type, subtype, retry, prot;
} fc_t;

void parse_fc(const uint8_t *raw, fc_t *f)
{
    if (raw == NULL)
    {
        return;
    }

    if (f == NULL)
    {
        return;
    }

    uint16_t fc = ((raw[0] << 0) | (raw[1] << 8));
    f->prot |= (fc >> 2) & 0x3;
    f->retry |= (fc >> 4) & 0x3;

    f->subtype |= (fc >> 11) & 0x1;
    // likewise
}

size_t highest_bit(uint32_t num)
{
    size_t count = 0;

    while (num >>= 1)
        count++;

    return count;
}

uint32_t next_pw2(uint32_t num)
{
    if (num == 0)
    {
        return 1;
    }

    num--;

    num |= num >> 16;
    num |= num >> 8;
    num |= num >> 4;
    num |= num >> 2;
    num |= num >> 1;

    return (num + 1);
}

uint32_t rot_32(uint32_t num, uint8_t k)
{
    k &= 31;

    return ((num >> k) | (num << (32 - k)));
}

int parity(int num)
{
    int par = 0;

    while (num)
    {
        if (num & 1u)
        {
            par ^= (num & 1u);
        }
        num >>= 1;
    }
}

uint8_t swap_bytes(uint8_t num)
{
    return ((num >> 8) | (num << 8));
}

#define BITMAK(h, l) (((1u << (h - l + 1)) - 1) << l)

size_t my_strlen(const char *s)
{
    if (s == NULL)
    {
        return 0u;
    }

    size_t counter = 0;
    while (*s)
    {
        counter++;
        s++;
    }

    return counter;
}

char *my_strcpy(char *dst, const char *src)
{
    if (dst == NULL || src == NULL)
    {
        return NULL;
    }

    char *ret = dst;

    while (*dst++ = *src++)
        ;

    return ret;
}

void rev_string(char *s)
{
    if (s == NULL)
    {
        return;
    }

    char *temp = s;
    while (*temp)
        temp++;

    temp--;

    while (s < temp)
    {
        char t = *s;
        *s = *temp;
        *temp = t;

        s++;
        temp--;
    }

    return;
}

char *str(const char *src, char *str)
{
    if (src == NULL)
    {
        return NULL;
    }

    if (str == NULL)
    {
        return NULL;
    }

    for (; *src; src++)
    {
        const char *s = src, *needle = str;
        while (*s && *needle && (*s == *needle))
        {
            s++;
            needle++;
        }

        if (*needle == '\0')
            return *src;
    }

    return NULL;
}

int my_atoi(const char *s)
{
    if (s == NULL)
    {
        return -1;
    }

    while (*s == ' ')
    {
        s++;
    }

    int sign = 1;

    if (*s == '+')
    {
        sign = 1;
        s++;
    }
    else if (*s == '-')
    {
        s++;
        sign = -1;
    }

    int result = 0;

    while (*s)
    {
        if (*s >= '0' && *s <= '9')
        {
            result += (result * 10) + (*s - '0');

            if (sign * result >= INT_MAX)
                return INT_MAX;
            if (sign * result <= INT_MIN)
                return INT_MIN;
        }
        else
        {
            return -1;
        }
    }

    return sign * result;
}

int is_palindrome(const char *s)
{
    if (s == NULL)
    {
        return -1;
    }

    char *temp = s;

    while (temp)
    {
        temp++;
    }

    temp--;

    while (s < temp)
    {
        if (*s != *temp)
        {
            return -1;
        }

        s++;
        temp--;
    }

    return 1;
}

void remove_dup(char *s)
{
    if (s == NULL)
    {
        return;
    }

    char freq[256] = {0};

    char *temp = s;
    int write = 0;

    for (; *temp != '\0'; temp++)
    {
        unsigned char c = *temp;

        if (freq[c] == 0)
        {
            s[write++] = c;
            freq[c]++;
        }
    }

    s[write] = '\0';

    return;
}

void char_occurance(const char *s, int freq[256])
{
    memset(freq, 0, 256 * sizeof(int));

    while (*s)
    {
        freq[(unsigned char)*s]++;
        s++;
    }

    return;
}

int is_anagram(const char *s, const char *t)
{
    if (s == NULL || t == NULL)
    {
        return -1;
    }

    int freq[256] = {0};

    for (; *s; s++)
    {
        freq[*s]++;
    }

    for (; *t; t++)
    {
        freq[*t]--;
    }

    for (int i = 0; i < 256; i++)
    {
        if (freq[i] != 0)
        {
            return -1;
        }
    }

    return 1;
}

void *mem_set(void *s, size_t n, int val)
{
    if (s == NULL)
    {
        return;
    }

    char *str = (char *)s;

    while (n--)
    {
        *str = (char *)val;
        str++;
    }

    return s;
}

void *memcpy(const void *src, void *dst, size_t n)
{
    if (src == NULL)
    {
        return NULL;
    }

    if (dst == NULL)
    {
        return NULL;
    }

    const char *s = (const char *)src;
    char *d = (char *)d;

    while (n--)
    {
        if (*s)
            *d++ = *s++;
        else
            break;
    }

    while (n--)
    {
        *d++ = '\0';
    }
}

void *my_memmove(const void *src, void *dest, size_t n)
{
    if (src == NULL || dest == NULL || !n)
        return NULL;

    const char *s = (const char *)src;
    char *d = (char *)dest;

    if (s > d)
    {
        for (size_t i = 0; i < n; i++)
        {
            d[i] = s[i];
        }
    }
    else
    {
        for (size_t i = n - 1; i >= 0; i--)
        {
            d[i] = s[i];
        }
    }

    return dest;
}

typedef struct node
{
    uint8_t data[32];
    uint8_t len;
} ssid_t;

bool validate_ssid(const uint8_t *buf, size_t buf_size, ssid_t *out)
{
    if (buf == NULL || !buf_size || out == NULL)
    {
        return false;
    }

    if (buf_size > 32)
    {
        return false;
    }

    out->len = (uint8_t)buf_size;

    if (buf_size)
        memcpy(out->data, buf, buf_size);

    return 0;
}

int memcmp(const char *src, char *dest, size_t n)
{
    while (n--)
    {
        if (*src++ != *dest++)
            return ((int)*src - (int)*dest);
    }

    return 0;
}

typedef int (*calc_func_handler)(int, int);

int sum(int a, int b);
int sub(int a, int b);

int sum(int a, int b)
{
    return a + b;
}

int sub(int a, int b)
{
    return a - b;
}

calc_func_handler arr[] = {sum, sub};

void func(void)
{
    int result = arr[1](2, 3);
    // print it
}

typedef struct node
{
    int data;
    struct node *next;
} node;

void insert_head(node **head, int val)
{
    if (*head == NULL || !head)
    {
        return;
    }

    node *new_node = (node *)malloc(sizeof(node));
    if (new_node == NULL)
        return;

    new_node->data = val;

    if (*head == NULL)
    {
        *head = new_node;
        new_node->next = NULL;
    }

    return;
}

char *strncpy(const void *src, char *dest, size_t n)
{
    if (src == NULL)
    {
        return NULL;
    }
    if (dest == NULL)
    {
        return NULL;
    }

    if (n == 0)
    {
        return dest;
    }

    const char *s = (const char *)src;
    char *d = (char *)dest;

    size_t i = 0;
    for (i; i < n - 1 && *s; i++)
    {
        d[i] = s[i];
    }

    d[i] = '\0';

    return dest;
}

void rev_range(char *str, int left, int right)
{
    if (str == NULL)
    {
        return;
    }

    while (left < right)
    {
        char t = str[left];
        str[left++] = str[right];
        str[right--] = t;
    }

    return;
}

bool is_int(const char *str)
{
    if (str == NULL)
    {
        return false;
    }

    if (*str == '+' || *str == '-')
    {
        str++;
    }

    if (*str == NULL)
    {
        return false;
    }

    while (*str)
    {
        if (*str >= '9' && *str <= '0')
            return false;

        str++;
    }

    return true;
}

char *my_strchr(const char *str, char ch)
{
    if (str == NULL)
    {
        return NULL;
    }

    while (*str)
    {
        if (*str == ch)
        {
            return (char *)ch;
        }
        str++;
    }

    return (ch == ' ') ? (char *)str : NULL;
}

node *rev_head(node *head)
{
    if (head == NULL)
    {
        return NULL;
    }

    node *prev = NULL, *Next = NULL, *curr = head;
    ;
    while (curr)
    {
        Next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = Next;
    }

    return prev;
}

node *middle_nod(node *head)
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

bool detect_cycle(node *head)
{
    if (head == NULL)
    {
        return NULL;
    }

    node *slow = head;
    node *fast = head;

    while (fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
        {
            return true;
        }
    }

    return false;
}

node *merged_ll(node *a, node *b)
{
    if (a == NULL)
        return b;

    if (b == NULL)
        return a;

    node *m = a;
    node *n = b;

    node dummy = {0, NULL};

    node *temp = &dummy;

    while (m && n)
    {
        if (m->data <= n->data)
        {
            temp->next = m;
            m = m->next;
        }
        else
        {
            temp->next = n;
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

    return &dummy.next;
}

node *kth_node_from_last(node *head, int k)
{
    if (head == NULL)
    {
        return NULL;
    }

    node *slow = head;
    node *fast = head;

    while (k--)
    {
        fast = fast->next;
    }

    while (fast)
    {
        slow = slow->next;
        fast = fast->next;
    }

    return slow;
}

int missing_number(int *a, int n)
{
    if (a == NULL)
    {
        return -1;
    }

    int expected = (n * (n - 1)) / 2;

    int real = 0;
    for (int i = 0; i < n; i++)
    {
        real += a[i];
    }

    return (expected - real);
}

void remove_cycle(node *head)
{
    if (head == NULL)
    {
        return;
    }

    node *slow = head, *fast = head;

    while (fast && fast->next)
    {

        if (slow == fast)
        {
            break;
        }

        slow = slow->next;
        fast = fast->next->next;
    }

    slow = head;
    if (slow != fast)
    {
        while (slow->next != fast->next)
        {
            slow = slow->next;
            fast = fast->next;
        }

        fast->next = NULL;
    }
    else
    {
        while (slow != fast->next)
        {
            slow = slow->next;
            fast = fast->next;
        }

        fast->next = NULL;
    }
}

#define RB 16
#define MASK (RB - 1)

typedef struct node
{
    uint8_t *buf;
    uint8_t buf_len;

    volatile uint8_t head;
    volatile uint8_t tail;
    volatile uint8_t count;
} rb_t;

int rb_get(rb_t *rb, uint8_t *in)
{
    if (rb == NULL || in == NULL)
        return -1;

    if (rb->head == rb->tail)
        return -1;

    // mem_barrier
    *in = rb->buf[rb->tail];
    rb->tail = (rb->tail + 1) & MASK;

    return 1;
}

int rb_put(rb_t *rb, uint8_t val)
{
    if (rb == NULL)
        return -1;

    if (rb->count == MASK)
        return -1;

    rb->buf[rb->head] = val;

    // mem_barrier
    rb->head = (rb->head + 1) & MASK;

    return 1;
}

typedef enum
{
    ST_DISC,
    ST_SCAN,
    ST_AUTH,
    ST_ASSOC,
    ST_CONN,

    ST_MAX
} state_t;

typedef enum
{
    EV_START,
    EV_DONE,
    EV_OK,
    EV_FAIL,
    EV_DEAUTH,

    EV_MAX
} event_t;

typedef state_t (*tfn_handler)(void);

state_t do_scan(void)
{
    return ST_SCAN;
}

state_t do_auth(void)
{
    return ST_AUTH;
}

state_t do_assoc(void)
{
    return ST_ASSOC;
}

state_t do_conn(void)
{
    return ST_CONN;
}

static tfn_handler fsm[ST_MAX][EV_MAX] =
    {
        [ST_DISC] = {[EV_START] = do_scan},
        [ST_SCAN] = {[EV_DONE] = do_auth},
};

state_t g_st = ST_DISC;
void on_event(event_t ev)
{
    tfn_handler fn = fsm[g_st][ev];
}

#define DEBOUNCE_CNT 5

static int last_state = 1, current_state = 0, count = 0;

int debounce(int raw)
{
    if (raw == last_state)
    {
        if (++count >= DEBOUNCE_CNT)
        {
            current_state = raw;
        }
    }
}

#define container_of(ptr, type, member) ((type *)((char *)(ptr) - offsetof(type, member)))

