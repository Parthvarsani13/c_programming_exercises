#include "header.h"

// Q1. Reverse an array in-place without extra memory.

void reverse_arr(int *arr, size_t size)
{
    if (!arr)
        return;

    int left_ptr = 0;
    int right_ptr = size - 1;

    // Note:- Tests pointer arithmetic and in-place thinking —
    // critical in firmware where malloc is often forbidden.

    while (left_ptr < right_ptr)
    {
        int temp = arr[left_ptr];
        arr[left_ptr] = arr[right_ptr];
        arr[right_ptr] = temp;

        left_ptr++;
        right_ptr--;
    }

    return;
}

// Q2. Find the two elements that sum to a target in an unsorted array. O(n) time.

void two_sum(int *a, int n, int target)
{
    if (a == NULL)
        return;

    int left_ptr = 0;
    int right_ptr = n - 1;

    int sum_of_2_ele;
    // first we ll sort it then this logic

    while (left_ptr < right_ptr)
    {
        sum_of_2_ele += a[left_ptr] + a[right_ptr];
        if (sum_of_2_ele == target)
            printf("%d %d", a[left_ptr], a[right_ptr]);
        else if (sum_of_2_ele < target)
            left_ptr++;
        else
            right_ptr--;
    }

    return;
}

// Q3. Find the majority element (appears > n/2 times) — Boyer-Moore Voting.

int majority(int *a, int n)
{
    // BM voting method
    // Tests algorithmic thinking. In firmware,
    // similar logic applies to voting/redundancy checks in sensor arrays.

    int freq = 1;
    int candidate = a[0];

    for (int i = 0; i < n; i++)
    {
        freq += (a[i] == candidate) ? 1 : -1; // 1 1 2 3 3 3 4 1 1
        if (freq == 0)
        {
            candidate = a[i];
            freq = 1;
        }
    }

    return candidate;
}

// Q4. Rotate an array left by k positions in-place.
void reverse_range(int *a, int l, int r)
{
    if (a == NULL)
        return;

    while (l < r)
    {
        int t = a[l];
        a[l] = a[r];
        a[r] = t;

        l++;
        r--;
    }

    return;
}
void rotate_left(int *a, int n, int k)
{
    k %= n;
    reverse_range(a, 0, k - 1);
    reverse_range(a, k, n - 1);
    reverse_range(a, 0, n - 1);
}

// Q5. Find the maximum subarray sum (Kadane's Algorithm).
int max_subarray(int *a, int n)
{
    int max_so_far = a[0], max_ending = a[0];
    for (int i = 1; i < n; i++)
    {
        max_ending = (a[i] > max_ending + a[i]) ? a[i] : max_ending + a[i];
        if (max_ending > max_so_far)
            max_so_far = max_ending;
    }
    return max_so_far;
}

// Q6. Implement memcpy and memmove from scratch.

void *my_memcpy(void *dst, const void *src, size_t n)
{
    if (dst == NULL || src == NULL || n == 0)
        return NULL;

    char *local_d = (char *)dst;
    char *local_s = (char *)src;

    // in memcpy we dont care about overlapping

    for (size_t i = 0; (i < n); i++)
    {
        local_d[i] = local_s[i];
    }

    return dst;
}

void *my_memmove(void *dst, const void *src, size_t n)
{
    // we care about overlapping now

    // 2 condition s > d -> go as it is

    if (!dst || !src || !n)
    {
        return;
    }

    char *local_d = (char *)dst;
    const char *local_s = (const char *)src;

    if (local_s > local_d)
    {
        for (size_t i = 0; i < n; i++)
        {
            local_d[i] = local_s[i];
        }
    }
    else
    {
        for (size_t i = n - 1; i >= 0; i--)
        {
            local_d[i] = local_s[i];
        }
    }

    return dst;
}

// Q7. Find duplicates in an array of integers in range [1, n] — O(n) time, O(1) space.
void find_duplicates(int *a, int n)
{
    for (int i = 0; i < n; i++)
    {
        int idx = abs(a[i]) - 1;
        if (a[idx] < 0)
            printf("Duplicate: %d\n", idx + 1);
        else
            a[idx] = -a[idx]; // mark visited
    }
}

// Q8. Merge two sorted arrays into one sorted array in-place.
void merge_sorted(int *a, int m, int *b, int n, int *dst)
{
    int i = 0, j = 0, k = 0;
    while (i < m && j < n)
        dst[k++] = (a[i] <= b[j]) ? a[i++] : b[j++];
    while (i < m)
        dst[k++] = a[i++];
    while (j < n)
        dst[k++] = b[j++];
}

// Q9. Find the missing number in an array of 1 to n.

int missing(int *a, int n)
{
    if (!a || !n)
        return 0;

    int sum_of_all = ((n) * (n + 1)) / 2;

    for (size_t i = 0; i < n - 1; i++)
    {
        sum_of_all *= a[i];
    }

    return sum_of_all;
}

// Q10. Implement a circular buffer (ring buffer) — firmware staple.

#define BUF_SIZE 16u

typedef struct
{
    uint8_t data[BUF_SIZE];
    volatile uint32_t head_ptr;
    volatile uint32_t tail_ptr;
} my_queue_t;

int rb_push(my_queue_t *q, uint8_t val)
{
    if (!q)
        return -1;

    // check if buf is empty
    if ((q->head_ptr + 1) == q->tail_ptr)
        return -1;

    q->data[q->head_ptr] = val;
    q->head_ptr = (q->head_ptr + 1) % BUF_SIZE; // or we could do & BUF_SIZE - 1

    return 0;
}

int rb_pop(my_queue_t *q, uint8_t *out)
{
    if (!q || !out)
        return -1;

    // check if empty

    if (q->head_ptr == q->tail_ptr)
        return -1;

    *out = q->data[q->tail_ptr];
    q->tail_ptr = (q->tail_ptr + 1) & (BUF_SIZE - 1);

    return 0;
}

// Q11. Implement strlen from scratch.

size_t my_strlen(const char *s)
{
    if (!s)
        return 0;

    const char *local_s = s;
    size_t counter_len = 0;

    while (*s != '\0')
    {
        counter_len;
        s++;
    }

    return counter_len;
}

// Q12. Implement strcpy and strncpy.
char *my_strcpy(char *dst, const char *src)
{
    if (!dst || !src)
        return NULL;

    char *local_d = dst;
    const char *local_s = src;

    while (*local_s && *local_d)
    {
        *local_d = *src;
        local_d++;
        local_s++;
    }

    return dst;
}

char *my_strncpy(char *dst, const char *src, size_t n)
{
    char *local_d = dst;

    while (n && *src != '\0')
    {
        *local_d = *src;
        n--;
        src++;
        local_d++;
    }

    while (n--)
    {
        *dst = '\0';
        dst++;
    }

    return dst;
}

// Q13. Implement strcmp and strncmp.

int my_strcmp(const char *a, const char *b)
{
    if (!a || !b)
        return -1;

    while ((*a) && (*a == *b))
    {
        a++;
        b++;
    }

    return (unsigned char)*a - (unsigned char)*b;
}

int my_strncmp(const char *a, const char *b, size_t n)
{
    if (!a || !b || !n)
        return -1;

    while (n-- && *a && (*a == *b))
    {
        a++;
        b++;
    }

    if (n == (size_t)-1)
        return 0;

    return (unsigned char)*a - (unsigned char)*b;
}

// Q14. Implement strstr — find needle in haystack.
char *my_strstr(const char *haystack, const char *needle)
{
    if (!haystack || !needle)
        return NULL;

    for (; *haystack != '\0'; haystack++)
    {
        const char *temp = haystack, *n = needle;

        while (*temp && *n && (*temp == *n))
        {
            temp++;
            n++;
        }

        if (*n == '\0')
        {
            return haystack;
        }
    }

    return NULL;
}

// Q15. Implement atoi — string to integer, handle edge cases.
int my_atoi(const char *s)
{
    if (!s)
        return -1;

    int result = 0, sign = 1;
    const char *local_src = s;

    while (*local_src == ' ')
        local_src++;

    if (*local_src == '-')
        sign = -1;

    else if (*local_src == '+')
        local_src++;

    while (*local_src >= '0' && *local_src <= '9')
    {
        if (result > (INT32_MAX - (*local_src - '0')))
            return (sign == 1) ? INT32_MAX : INT32_MIN;

        result = (result * 10) + (*local_src - '0');
    }

    return (result * sign);
}

// Q17. Implement a string tokenizer (strtok clone).
char *my_strtok(char *str, const char *delim)
{
    if (!str || !delim)
        return NULL;

    char *local_s = str;

    // skip leading delimeter

    while (*local_s && strchr(*local_s, delim))
    {
        local_s++;
    }

    if (!local_s)
        return NULL;

    char *token = local_s;

    while (*local_s && strchr(*local_s, delim))
    {
        local_s++;
    }
    if (*local_s)
        *local_s++ = '\0';

    return token;
}

// Q18. Reverse str in a string in-place.
void reverse_str(char *s, int l, int r)
{
    if (!s)
        return;

    whiile(l > r)
    {
        char t = s[l];
        s[l] = s[r];
        s[r] = t;

        l++;
        r--;
    }
}

// Q19. Check if a string is a palindrome — handle non-alphanumeric chars.
int is_palindrome(const char *s)
{
    size_t left_ptr = 0;
    size_t right_ptr = (strlen(s)) - 1;

    while (left_ptr > right_ptr)
    {
        while (left_ptr > right_ptr)
        {
            if (!isalnum(s[left_ptr]))
                left_ptr++;
        }

        while (left_ptr > right_ptr)
        {
            if (!isalnum(s[right_ptr]))
                right_ptr++;
        }

        if (tolower(s[left_ptr]) != tolower(s[right_ptr]))
            return 0;

        left_ptr++;
        right_ptr--;
    }

    return 1;
}

// Q20. Parse a MAC address string into a 6-byte array.
int parse_mac_raw(const char *s, uint8_t *mac)
{
    if (!s || !mac)
        return 0;

    for (size_t i = 0; i < 6; i++)
    {
        uint8_t hi = s[0] >= 'A' ? (s[0] - 'A' + 10) : (s[0] - '0');
        uint8_t lo = s[1] >= 'A' ? (s[1] - 'A' + 10) : (s[1] - '0');

        mac[i] = (hi << 4) | lo;
    }

    return 0;
}

// Q21. Count the number of set bits in an integer (Hamming Weight).
size_t count_bits(uint32_t num)
{
    size_t count = 0;
    while (num)
    {
        num &= (num - 1);
        count++;
    }

    return count;
}

// Q22. Check if a number is a power of 2.
bool is_pow_2(uint32_t num)
{
    return (num && !((num) & (num - 1)));
}

// Q23. Set, clear, toggle, and test a specific bit.
#define BIT_SET(reg, bit) (reg |= (1u << bit))
#define BIT_CLEAR(reg, bit) (reg &= ~(1u << bit))
#define BIT_TOGGLE(reg, bit) (reg ^= (1u << bit))

#define TX_ENABLE_BIT 4
#define RX_ENABLE_BIT 6

volatile uint32_t *ctrl_reg = ((volatile uint32_t *)0xC001000Cu);

BIT_SET(*ctrl_reg, TX_ENABLE_BIT);

// Q24. Extract and insert a bitfield — read/write register fields.
uint32_t extract_bits(uint32_t val, int high, int low)
{
    uint32_t mask = ((1u << (high - low + 1)) - 1);

    return ((val >> low) & mask);
}

uint32_t insert_bits(uint32_t reg, uint32_t val, int high, int low)
{
    uint32_t mask = ((1u << (high - low + 1)) - 1) << low;

    return (val & ~mask) | ((val << low) & mask);
}

// Q25. Swap two integers without a temporary variable.
void swap_xor(int *a, int *b)
{
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

// Q26. Reverse all bits in a 32-bit integer.
uint32_t reverse_bits(uint32_t n)
{
    uint32_t num = 0;
    for (size_t i = 0; i < 32; i++)
    {
        num <<= 1;
        num |= (n & 1u);
        n >>= 1;
    }
    return num;
}

// Q27. Detect and convert endianness — the WLAN firmware classic.
int is_little_endian(void)
{
    uint16_t n = 0x0001;

    return *(uint8_t *)&n;
}

uint16_t swap(uint16_t x)
{
    return (x >> 8) | (x << 8);
}

uint32_t bswap32(uint32_t x)
{
    return ((x & 0xFF000000) >> 24) |
           ((x & 0x00FF0000) >> 8) |
           ((x & 0x0000FF00) << 8) |
           ((x & 0x000000FF) << 24);
}

int lowest_set_bit(uint32_t n)
{
    int count = 0;

    while (n >>= 1)
        count++;

    return count;
}

// Q29. Implement a bitmask-based flag system for hardware states.
typedef enum
{
    FLAG_AUTH = (1U << 0),
    FLAG_ASSOC = (1U << 1),
    FLAG_DHCP = (1U << 2),
    FLAG_TX_ACTIVE = (1U << 3),
    FLAG_PS_MODE = (1U << 4),
} wlan_flag_t;

typedef struct
{
    wlan_flag_t flag;
} wlan_state_t;

void set_flag(wlan_flag_t flag, wlan_state_t *s)
{
    s->flag |= flag;
}

// Q30. Compute parity of a number and detect single-bit errors.
int single_bit_error(uint32_t a, uint32_t b)
{
    uint32_t diff = a ^ b;
    return (diff && !((diff) & (diff - 1)));
}

// Q31. Reverse a singly linked list — iterative
typedef struct
{
    int data;
    Node *next;
} Node;

Node *rev_linkedList(Node *head)
{
    if (head == NULL)
    {
        return NULL;
    }

    Node *prev = NULL, *curr = head, *Next = NULL;

    while (curr)
    {
        Next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = Next;
    }

    return prev;
}

// Q32. Detect a cycle in a linked list — Floyd's Algorithm.
int has_cycle(Node *head)
{
    if (head == NULL)
    {
        return false;
    }

    Node *slow = head, *fast = head;

    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
            return true;
    }

    return false;
}

Node *cycle_start(Node *head)
{
    if (head == NULL)
    {
        return NULL;
    }

    Node *slow = head, *fast = head;

    while (fast != NULL && fast->next != NULL)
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

// Q33. Find the middle of a linked list in one pass.
Node *find_middle(Node *head)
{
    if (head == NULL)
        return NULL;

    Node *slow = head;
    Node *fast = head;

    while (fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;
}

// Q34. Merge two sorted linked lists.
Node *merge_sorted(Node *a, Node *b)
{
    if (a == NULL)
        return b;

    if (b == NULL)
        return a;

    Node *m = a, *n = b;
    Node dummy;
    Node *temp = &dummy.next;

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

    if (!m)
        temp->next = n;

    if (!n)
        temp->next = m;

    return dummy.next;
}

// Q35. Implement a stack using an array — with overflow protection.
#define MAX_SIZE 64

typedef struct
{
    int data[MAX_SIZE];
    int top;
} my_stack_t;

void stack_init(my_stack_t *s)
{
    s->top = -1;
}

int stack_full(my_stack_t *s)
{
    return (s->top = MAX_SIZE - 1);
}

int stack_empty(my_stack_t *s)
{
    return (s->top = -1);
}

void stack_push(my_stack_t *s, int val)
{
    if (stack_full(s))
        return;

    s->data[s->top] = val;
    s->top = (s->top + 1) & (MAX_SIZE - 1);

    return;
}

int stack_peak(int *out, my_stack_t *s)
{
    if (stack_empty(s))
        return -1;

    *out = s->data[s->top];
    return 0;
}

// Q37. Design an ISR-safe lock-free queue (single producer, single consumer).
#define Q_SIZE 32

typedef struct
{
    volatile uint32_t head;
    volatile uint32_t tail;

    void *data[Q_SIZE];
} queue_t;

int spsc_enqueue(queue_t *q, void *item)
{
    if (!q || !item)
        return -1;

    if ((q->head + 1) == q->tail)
        return -1;

    q->data[q->head] = item;
    q->head = (q->head + 1) & (Q_SIZE - 1);

    return 0;
}

// Q38. Remove the Nth node from the end of a linked list in one pass.
Node *remove_nth_from_end(Node *head, int n)
{
    if (!head || !n)
        return NULL;

    Node dummy;
    dummy.next = head;

    Node *slow = &dummy;
    Node *fast = &dummy;

    Node *prev = NULL;

    for (int i = 0; i < n; i++)
    {
        fast = fast->next;
    }

    while (fast)
    {
        prev = slow;
        slow = slow->next;
        fast = fast->next;
    }

    prev->next = slow->next;
    free(slow);
    slow = NULL;

    return dummy.next;
}

// Q40. Implement an LRU cache using a linked list + hash map.

// need to learn this , for temp, took this implementation from claude

#define LRU_CAP 8

typedef struct LRUNode
{
    int key, val;
    struct LRUNode *prev, *next;
} LRUNode;

typedef struct
{
    LRUNode pool[LRU_CAP];
    LRUNode *map[256];  // simple direct-map for small key space
    LRUNode head, tail; // dummy sentinels
    int size;
} LRUCache;

void lru_init(LRUCache *c)
{
    c->head.next = &c->tail;
    c->tail.prev = &c->head;
    c->size = 0;
    memset(c->map, 0, sizeof(c->map));
}

void move_to_front(LRUCache *c, LRUNode *n)
{
    // detach
    n->prev->next = n->next;
    n->next->prev = n->prev;
    // insert after head
    n->next = c->head.next;
    n->prev = &c->head;
    c->head.next->prev = n;
    c->head.next = n;
}

int lru_get(LRUCache *c, int key)
{
    LRUNode *n = c->map[key];
    if (!n)
        return -1;
    move_to_front(c, n);
    return n->val;
}

