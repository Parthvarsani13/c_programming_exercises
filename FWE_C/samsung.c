#include "header.h"

// ring buffer
typedef struct
{
    uint8_t *data;
    uint8_t size_of_buf;

    uint8_t head_ptr;
    uint8_t tail_ptr;

    uint8_t count;
} samsung_t;

// init the buffer
void buf_init(samsung_t *s, uint8_t size)
{
    if (s == NULL)
        return;

    s->size_of_buf = size;

    s->head_ptr = 0;
    s->tail_ptr = 0;
    s->count = 0;
}

bool is_full(samsung_t *s)
{
    if (s == NULL)
        return false;

    if (((s->head_ptr + 1) & (s->size_of_buf - 1)) == s->tail_ptr)
        return true;

    return false;
}

bool is_empty(samsung_t *s)
{
    if (s == NULL)
        return false;

    if (((s->head_ptr) & (s->size_of_buf - 1)) == s->tail_ptr)
        return true;

    return false;
}

uint8_t peek(samsung_t *s)
{
    if (s == NULL)
        return 0;

    if (is_empty(s))
        return 0;

    return s->data[s->head_ptr];
}

uint8_t count(samsung_t *s)
{
    return s->count;
}

bool push(samsung_t *s, uint8_t val)
{
    if (s == NULL)
        return false;

    if (is_full(s))
        return false;

    s->data[s->head_ptr] = val;
    s->count++;
    s->head_ptr = (s->head_ptr + 1) & (s->size_of_buf - 1);

    return true;
}

bool pop(samsung_t *s, uint8_t *out)
{
    if (s == NULL)
        return false;

    if (is_empty(s))
        return false;

    *out = s->data[s->tail_ptr];
    s->tail_ptr = (s->tail_ptr + 1) & (s->size_of_buf - 1);
    s->count--;

    return true;
}

void safe_strcpy(void *dst, size_t dst_sz, const void *src)
{
    if (dst == NULL || dst_sz == 0u)
        return;

    if (src == NULL)
        return;

    char *local_dst = (char *)dst;
    const char *local_src = (const char *)src;

    size_t i = 0;
    for (; (i < dst_sz - 1) && local_src[i] != '\0'; i++)
    {
        local_dst[i] = local_src[i];
    }

    if (local_src[i] == '\0')
    {
        for (size_t j = i; j < dst_sz - 1; j++)
        {
            local_dst[i] = '\0';
        }
    }

    local_dst[dst_sz] = '\0';

    return;
}

char *safe_strcat(void *dst, size_t dst_sz, const void *src)
{
    if (dst_sz == 0)
        return NULL;

    if (dst == NULL)
        return src;

    if (src == NULL)
        return dst;

    char *local_dst = (char *)dst;
    const char *local_src = (const char *)src;

    while (*local_dst != '\0')
        local_dst++;

    size_t i = 0;
    for (; (i < dst_sz - 1) && local_src != NULL; i++)
    {
        local_dst[i] = local_src[i];
    }

    for (size_t j = i; j < (dst_sz - 1); j++)
    {
        local_dst[i] = '\0';
    }

    local_dst[dst_sz] = '\0';

    return dst;
}

// linked list

typedef struct
{
    int seq;
    ll *next;
} ll;

// push front

ll *push_front(ll *head, int val)
{
    ll *new_node = (ll *)malloc(sizeof(ll));
    if (new_node == NULL)
        return NULL;

    new_node->seq = val;
    new_node->next = NULL;

    if (head == NULL)
    {
        head = new_node;
    }
    else
    {
        new_node->next = head;
        head = new_node;
    }

    return head;
}

// push back

ll *push_back(ll *head, int val)
{
    ll *new_node = (ll *)malloc(sizeof(ll));
    if (new_node == NULL)
        return NULL;
    new_node->seq = val;
    new_node->next = NULL;

    if (head == NULL)
    {
        head = new_node;
    }
    else
    {
        ll *temp = head;

        while (temp->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = new_node;
    }

    return head;
}

// remove specific node

ll *delete_node(ll *head, int key)
{
    ll *curr = head;

    while (curr->next->seq != key)
    {
        curr = curr->next;
    }

    ll *del = curr->next;
    curr->next = del->next;
    free(del);
    del = NULL;

    return head;
}

void iterate(ll *head)
{
    while (head != NULL)
    {
        head = head->next;
    }

    return;
}

uint8_t pop_front(ll *head)
{
    if (head == NULL)
        return NULL;

    return head->seq;
}

// callback registery

#define MAX_CBS 10

typedef enum
{
    EVENT_START,
    EVENT_SCAN_DONE,
    EVENT_AUTH_OK,
    EVENT_AUTH_FAIL,
    EVENT_ASSOC_OK,
    EVENT_ASSOC_FAIL,
    EVENT_TIMEOUT,
    EVENT_DISCONNECT,
    EVENT_MAX
} wifi_event_t;

typedef enum
{
    STATE_IDLE,
    STATE_SCANNING,
    STATE_AUTHENTICATING,
    STATE_ASSOCIATING,
    STATE_CONNECTED,
    STATE_RETRY_WAIT,
    STATE_FAILED,
    STATE_MAX
} wifi_state_t;

typedef struct wifi_sm
{
    wifi_state_t state;
    int retry_count;
    int max_retries;
    bool timer_running;
} wifi_sm_t;

typedef void (*wifi_action_t)(wifi_sm_t *sm, wifi_event_t ev);

void scan_start(wifi_event_t *event, wifi_state_t *state);
void auth_start(wifi_event_t *event, wifi_state_t *state);
void assoc_start(wifi_event_t *event, wifi_state_t *state);
void timeout(wifi_event_t *event, wifi_state_t *state);
void disconnect(wifi_event_t *event, wifi_state_t *state);

typedef struct
{
    wifi_state_t next_state;
    wifi_action_t action;
    bool valid;
} transition_t;

static transition_t g_table[STATE_MAX][EVENT_MAX] =
    {
        [STATE_IDLE] =
            {
                [EVENT_START] = {STATE_SCANNING, scan_start, 1},
            },

        // likewise progreess the state machine accordingly
};

int wifi_sm_handle(wifi_sm_t *sm, wifi_event_t ev)
{
    if (sm == NULL)
        return -1;

    if (sm->state >= STATE_MAX || ev >= EVENT_MAX)
        return -1;

    transition_t tr;

    sm->state = tr.next_state;

    if (tr.action)
        tr.action(sm, ev);
}

// parsing

typedef struct
{
    uint8_t version;
    uint8_t type;
    uint16_t flag;
    uint16_t payload_len;
    uint8_t *payload;
    uint16_t checksum;
} mac_hdr_t __has_attribute(__packed__);

// validate total buffer length

bool parse_header_raw_data(mac_hdr_t *mc, const void *buf, size_t buf_len)
{
    if (mc == NULL)
        return false;

    if (buf == NULL)
        return false;

    if (buf_len == 0)
        return false;

    if (buf_len < 9)
        return false;

    const char *local_cpy = (const char *)buf;
    mc->version = local_cpy[0];
    mc->type = local_cpy[1];

    mc->flag = (((uint16_t)local_cpy[2] << 0) | (uint16_t)local_cpy[3] << 8);

    size_t total_needed = 1 + 1 + 2 + 2 + (size_t)buf_len + 2;

    if (buf_len < total_needed)
        return false;

    mc->payload = &buf[6];

    // likewise other assingmnet will be done
}

void reverse_array(uint32_t *arr, uint8_t size)
{
    if (!arr || !size)
        return;

    for (size_t i = 0, j = (size - 1); i < j; i++, j--)
    {
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

uint8_t duplicate_arr(uint8_t *arr, size_t size, size_t n)
{
    if (!arr || !size)
        return 0;

    uint32_t sum = 0;

    for (size_t i = 0; i < size; i++)
    {
        sum += arr[i];
    }

    uint32_t original_sum = ((n) * (n + 1)) / 2;

    return (sum - original_sum);
}

uint32_t my_strlen(const char *str, size_t size_str)
{
    if (!str || !size_str)
        return 0;

    uint32_t str_len = 0;

    for (; *str != '\0'; str++)
    {
        str_len++;
    }

    return str_len;
}

size_t count_set_bits(uint32_t num)
{
    if (!num)
        return 0;

    size_t counter_1 = 0;

    // method 1
    for (size_t i = 0; i < 32; i++)
    {
        if (num & 1u)
            counter_1++;

        num = num >> 1;
    }

    size_t counter_2;
    // method 2
    while (num)
    {
        num &= (num - 1);
        counter_2++;
    }

    return counter_1;
}

uint8_t swap_nibbles(uint8_t num)
{
    if (!num)
        return 0u;

    return (num << 8) | (num >> 8);
}

int two_sum_sorted(const int *arr, int n, int target, int *out_i, int *out_j)
{
    if (!arr || !n)
        return -1;

    if (!out_i || !out_j)
        return -1;

    for (size_t i = 0; i < n - 1; i++)
    {
        for (size_t j = 1; j < n; j++)
        {
            if (arr[i] + arr[j] == target)
            {
                *out_i = arr[i];
                *out_j = arr[j];
            }
            return 0;
        }
    }

    return -1;
}

void rev_array(int *arr, size_t lo, size_t hi)
{
    while (lo < hi)
    {
        int tmp = arr[lo];
        arr[lo] = arr[hi];
        arr[hi] = tmp;
    }
    lo++;
    hi--;
}

void rotate_array(int *arr, int n, int k)
{
    if (!arr || !n)
        return;

    if (!k)
        return;

    rev_array(arr, 0, n - 1);
    rev_array(arr, 0, k - 1);
    rev_array(arr, k, n - 1);

    return;
}

void *my_memmove(void *dst, const void *src, size_t n)
{
    if (!dst || !src)
        return NULL;

    if (!n)
        return NULL;

    char *local_dst = (char *)dst;
    const char *local_src = (const char *)src;

    if (local_src > local_dst)
    {
        for (size_t i = 0; (i < n) && (*local_src != '\0'); i++)
        {
            local_dst[i] = local_src[i];
        }
    }
    else
    {
        for (size_t j = (n - 1); j >= 0; j++)
        {
            local_dst[j] = local_dst[j];
        }
    }

    return dst;
}

int is_power_of_two(uint32_t x)
{
    if (!x)
        return 0;

    if (x && !((x) & (x - 1)))
        return 1;

    return 0;
}

uint32_t reverse_bits(uint32_t x)
{
    if (!x)
        return 0;

    uint32_t output = 0;

    while (x)
    {
        output = output << 1;
        output |= (x & 1u);
        x = x >> 1;
    }

    return output;
}

void *my_memcpy(void *dst, const void *src, size_t n)
{
    if (!dst || !src)
        return;

    if (!n)
        return;

    char *local_dst = (char *)dst;
    const char *local_src = (const char *)src;

    uintptr_t *prefix_ptr = &local_dst;
    uint32_t prefix = (*prefix_ptr % 4);

    prefix = (prefix > n) ? prefix : n;

    for (size_t i = 0; i < prefix; i++)
    {
        local_dst[i] = local_src[i];
    }

    local_dst++;

    *prefix_ptr = &(local_dst);
    uint32_t no_words = (n - prefix) / 4;

    uint32_t *word_local_dst = (uint32_t *)local_dst;
    uint32_t *word_local_src = (uint32_t *)local_src;

    for (size_t j = 0; j < no_words; j++)
    {
        word_local_dst[j] = word_local_src[j];
    }

    local_dst += (4 * no_words);
    local_src += (4 * no_words);

    uint32_t suffix = (n - prefix + (4 * no_words));

    for (size_t k = 0; k < suffix; k++)
    {
        local_dst[k] = local_src[k];
    }

    return;
}

size_t safe_strncpy(char *dst, const char *src, size_t dst_size)
{
    if (!dst || !dst_size)
        return 0;

    if (!src)
        return 0;

    char *local_dst = (char *)dst;
    const char *local_src = (const char *)src;

    size_t return_len = 0;

    for (size_t i = 0; (i < dst_size - 1) && *local_src != '\0'; i++)
    {
        local_dst[i] = local_src[i];
        return_len++;
    }

    local_dst[return_len + 1] = '\0';

    return (return_len + 1);
}

uint32_t bit_isolate(uint32_t reg, uint8_t pos)
{
    if (!reg)
        return 0u;

    if (pos > 31 && pos < 256)
        pos %= 32;

    uint32_t mask = (reg >> pos) & 1u;

    return (mask << pos);
}

uint32_t bit_set(uint32_t reg, uint8_t pos)
{
    if (!reg)
        return 0;

    if (pos > 31 && pos < 256)
        pos %= 32;

    return (1u << pos) | reg;
}

uint32_t bit_clear(uint32_t reg, uint8_t pos)
{
    if (!reg)
        return 0;

    if (pos > 31 && pos < 256)
        pos %= 32;

    return (reg &= ~(1u << pos));
}

uint32_t bit_toggle(uint32_t reg, uint8_t pos)
{
    if (pos > 31 && pos < 256)
        pos %= 32;

    return (reg ^= (1u << pos));
}

int find_first_set(uint32_t x)
{
    int set_bit_index = 0;

    if (!x)
        return 0;

    for (size_t i = 0; i < 32; i++)
    {
        if (x & 1u)
            return set_bit_index;

        x = x >> 1;
        set_bit_index++;
    }

    return -1;
}

typedef struct Node
{
    int data;
    struct Node *next;
} Node;

Node *ll_append(Node *head, int val)
{
    Node *new_node = (Node *)malloc(sizeof(Node));
    if (!new_node)
        return NULL;
    new_node->data = val;
    new_node->next = NULL;

    if (!head)
    {
        head = new_node;
    }
    else
    {
        Node *temp = head;

        while (temp->next)
        {
            temp = temp->next;
        }
        temp->next = new_node;
    }

    return head;
}

void ll_print(const Node *head)
{
    const Node *local_head = head;

    while (local_head)
    {
        printf("%d -> ", local_head->data);
        local_head = local_head->next;
    }

    return;
}

Node *reverse_ll(Node *head)
{
    if (!head)
        return NULL;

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

bool is_cycle_detcted(Node *head)
{
    if (!head)
        return false;

    Node *slow = head;
    Node *fast = head;

    while (fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
            return true;
    }

    return false;
}

Node *start_of_cycle(Node *head)
{
    if (!head)
        return NULL;

    Node *slow = head;
    Node *fast = head;

    Node *temp = NULL;

    while (fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
        {
            temp = slow;
            break;
        }
    }

    Node *head_of_cycle = head;

    while (head_of_cycle != temp)
    {
        temp = temp->next;
        head_of_cycle = head_of_cycle->next;
    }

    return temp;
}

Node *delete_node(Node *head, int key)
{
    if (head == NULL)
        return NULL;

    Node *del_node = NULL;

    Node *local_head = head;

    while (local_head->next->data != key)
    {
        local_head = local_head->next;
    }

    del_node = local_head->next;
    local_head->next = del_node->next;
    free(del_node);
    del_node = NULL;

    return head;
}

Node *ll_merge_sorted(Node *a, Node *b)
{
    if (!a && !b)
        return NULL;

    if (!a)
        return b;

    if (!b)
        return a;

    Node dummy;
    dummy.next = NULL;

    Node *temp = &dummy;

    while (a && b)
    {
        if (a->data <= b->data)
        {
            temp = a;
            a = a->next;
        }
        else
        {
            temp = b;
            b = b->next;
        }

        temp = temp->next;
    }

    if (!a)
        temp->next = b;

    if (!b)
        temp->next = a;

    return dummy.next;
}

Node *ll_middle(Node *head)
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

Node *ll_kth_from_end(Node *head, int k)
{
    if (head == NULL)
    {
        return NULL;
    }

    Node *slow = head;
    Node *fast = head;

    for (size_t i = 0; i < k; i++)
    {
        fast = fast->next;
    }

    Node *del = NULL;

    while (fast)
    {
        del = slow;
        slow = slow->next;
        fast = fast->next;
    }

    slow->next = del->next;
    free(del);
    del = NULL;

    return head;
}

typedef struct
{
    int data;
    Node *next;
} Node;

typedef struct
{
    Node *top;
} Stack;

void stack_init(Stack *s)
{
    if (!s)
        return;

    s->top = NULL;
}

void stack_push(Stack *s, int val)
{
    if (!s)
        return;

    Node *new_node = (Node *)malloc(sizeof(Node));
    if (!new_node)
        return;
    new_node->data = val;
    new_node->next = s->top;

    s->top = new_node;
}

int stack_pop(Stack *s, int *out)
{
    if (!s || !out)
        return -1;

    if (s->top == NULL)
        return -1;

    Node *tmp = s->top;
    *out = tmp->data;

    s->top = tmp->next;

    free(tmp);
    tmp = NULL;

    return 1;
}

int stack_peek(const Stack *s, int *out)
{
    if (!s || !s->top)
        return -1;

    *out = s->top->data;

    return 1;
}

int stack_empty(const Stack *s)
{
    if (!s)
        return -1;

    if (s->top == NULL)
        return 1;
}

int ll_is_palindrome(Node *head)
{
    if (!head)
        return NULL;

    if (head->next == NULL)
        return 1;

    Node *curr = head;
    Node *prev = NULL, *Next = NULL;

    while (curr)
    {
        Next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = Next;
    }

    Node *head_2 = head;

    while (prev && head_2)
    {
        if ((prev->data != curr->data))
            return 0;

        prev = prev->next;
        curr = curr->next;
    }

    return 1;
}

typedef struct
{
    int data;
    queue_t *next;
} queue_t;

typedef struct
{
    queue_t *head;
    queue_t *tail;
} my_q;

void queue_init(my_q *q)
{
    if (!q)
        return;

    q->head = NULL;
    q->tail = NULL;
}

void queue_enque(my_q *q, int data)
{
    if (!q)
        return;

    if (q->head->next == q->tail)
        return;

    queue_t *new_node = (queue_t *)malloc(sizeof(queue_t));
    if (!new_node)
        return;

    new_node->data = data;
    new_node->next = NULL;

    if (q->tail == NULL)
    {
        q->head = new_node;
        q->tail = new_node;
    }
    else
    {
        q->tail->next = new_node;
        new_node = q->tail;
    }
}

int queue_peek(const my_q *q, int *out)
{
    if (q->head == NULL)
        return 0;
    *out = q->head->data;
    return 1;
}

int queue_empty(const my_q *q)
{
    return q->head == NULL;
}

int dequeue(my_q *q, int *out)
{
    if (!out || !q)
        return -1;

    Node *tmp = q->head;
    *out = tmp->data;
    q->head = tmp->next;

    free(tmp);
    tmp = NULL;

    return 1;
}

uint32_t field_extract(uint32_t reg, uint8_t pos, uint8_t width)
{
    uint32_t mask = (1u << width) - 1;

    return (reg >> pos) & mask;
}

uint32_t field_insert(uint32_t reg, uint8_t pos, uint8_t width, uint32_t val)
{
    uint32_t mask = (1u << width) - 1;
    uint32_t val_fit = val & mask;

    return (reg & ~(mask)) | ((val_fit << pos));
}

int is_little_endian(void)
{
    uint32_t temp = 0x01;

    uint8_t *ptr = (uint8_t *)temp;

    if (*ptr)
        return 1;
    else
        return 0;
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
    uint16_t output = 0;

    if (!fc)
        return 0u;

    output |= (fc->proto_ver & 0x3) << 1;
    output |= (fc->frame_type & 0x3) << 3;

    output |= (fc->subtype & 0xF) << 7;
    output |= (fc->to_ds & 0x1) << 8;
    output |= (fc->from_ds & 0x1) << 9;

    return output;
}

void fc_unpack(uint16_t raw, FrameControl *fc)
{
    if (!fc || !raw)
        return;

    fc->proto_ver = (raw >> 0) & 0x3;
    fc->frame_type = (raw >> 2) & 0x3;
    fc->subtype = (raw >> 4) & 0xF;
    fc->to_ds = (raw >> 8) & 0x1;
    fc->from_ds = (raw >> 9) & 0x1;
}

typedef struct
{
    uint8_t buf[256];

    uint8_t head;
    uint8_t tail;

    uint8_t count;
} rb_t;

void rb_init(rb_t *rb)
{
    if (!rb)
        return;

    rb->head = 0;
    rb->tail = 0;

    rb->count = 0;
}

int rb_full(const rb_t *rb)
{
    if (rb == NULL)
        return -1;

    if ((rb->head + 1) == rb->tail)
        return 1;

    return 0;
}

int rb_empty(const rb_t *rb)
{
    if (rb == NULL)
        return -1;

    if (rb->count == 0)
        return 1;

    else
        return 0;
}

#define REG_ADDR *(volatile uint32_t *)0x40020010
#define SET_BIT (1u << 3)

uint32_t wait_and_read_data(void)
{
    REG_ADDR |= SET_BIT;
}

int32_t my_atoi(const char *s)
{
    if (!s)
        return 0;

    uint8_t sign_flag = 0;

    if (s[0] == "-")
        sign_flag = 1;

    int32_t result = 0;

    uint8_t str_len = 0;

    const char *local_str = s;

    while (*local_str)
    {
        local_str++;
        str_len++;
    }

    int32_t sum = 0;

    for (size_t i = str_len; i >= 0; i--)
    {
        if (local_str[i] >= '0' && local_str <= '9')
        {
            result = local_str[i] - '0';
            sum = (sum * 10) + result;
        }
    }

    if (sign_flag)
        return sum >= INT32_MAX ? INT32_MIN : (-1) * sum;
    else
        return sum >= INT32_MAX ? INT32_MAX : sum;
}

uint8_t buf_checksum(void *buf, size_t size)
{
    if (!buf || !size)
        return 0;

    char *local_str = (char *)buf;

    uint8_t xor_output = 0;
    size_t i = 0;
    while (local_str[i] != '\0')
    {
        xor_output ^= (local_str[i]);
        i++;
    }

    return xor_output;
}

typedef int (*cmp_fn)(const void *a,
                      const void *b);

int cmp_def(const void *a, const void *b)
{
    if (!a || !b)
        return -1;

    int result = *(int *)&a ^ *(int *)&b;

    if (result == 0)
        return 1;
    else
        return 0;
}

void *linear_search(const void *arr,
                    size_t nmemb,
                    size_t size,
                    const void *key,
                    cmp_fn cmp)
{
    if (!arr || !key)
        return NULL;

    uint8_t *local_arr = (uint8_t *)arr;
    uint8_t *local_key = (uint8_t *)key;

    for (size_t i = 0; i < nmemb; i++)
    {
        if (cmp(local_arr, local_key) == 0)
            return (void *)local_arr;
        local_arr++;
    }

    return NULL;
}

typedef void (*tlv_cb)(uint8_t type,
                       uint8_t length,
                       const uint8_t *value,
                       void *ctx);

int tlv_parse(const uint8_t *buf,
              size_t buf_len,
              tlv_cb cb,
              void *ctx)
{
    size_t i = 0;
    int total_fields = 0;

    while (i < buf_len)
    {
        uint8_t type;
        uint8_t t_len;

        if (buf == NULL || ctx == NULL)
            return 0;

        type = buf[i];

        if (type == 0xFFu)
            return total_fields;

        if (buf_len - i < 2)
            return -1;

        t_len = buf[i + 1];

        if ((buf_len - i) < (size_t)(2 + t_len))
            return -1;

        cb(type, t_len, &buf[i + 2], ctx);
        total_fields++;

        i += (size_t)(2 + t_len);
    }

    return total_fields;
}

int bin_search(const int *arr, size_t size, int target)
{
    if (!arr || !size)
        return -1;

    int lo = 0;
    int hi = size - 1;

    while (lo <= 1)
    {
        int mid = (lo + (hi - lo)) / 2;

        if (arr[mid] == target)
            return mid;
        else if (arr[mid] < target)
            lo = mid + 1;
        else
            hi = mid - 1;
    }

    return -1;
}

typedef struct DNode
{
    int data;
    struct DNode *next;
    struct DNode *prev;
} DNode;

DNode *dll_insert_after(DNode *node, int val)
{
    DNode *new_node;

    if (node == NULL)
    {
        return NULL;
    }

    new_node = (DNode *)malloc(sizeof(DNode));
    if (new_node == NULL)
    {
        return NULL;
    }

    new_node->data = val;
    new_node->prev = node;
    new_node->next = node->next;

    if (node->next != NULL)
        node->next->prev = new_node;

    node->next = new_node;

    return new_node;
}

void dll_delete_node(DNode *node)
{
    if (!node)
        return;

    if (node->prev != NULL)
    {
        node->prev->next = node->next;
    }

    if (node->next != NULL)
    {
        node->next->prev = node->prev;
    }

    free(node);
}

void *my_memset(void *dst, int c, size_t n)
{
    if (!dst)
        return NULL;

    uint8_t *ptr = (uint8_t *)dst;
    uint8_t byte = (uint8_t)c;

    size_t i;

    // byte aligneed copy
    if ((((uintptr_t)dst & 0x3U) == 0U) && ((n & 0x3U) == 0U))
    {
        uint32_t *ptr;
        uint32_t word;

        word = (uint32_t)byte;

        word |= (word << 8);
        word |= (word << 16);

        ptr = (uint32_t *)dst;

        for (i = 0; i < (n / 4U); i++)
        {
            ptr[i] = word;
        }

        return dst;
    }

    for (i = 0; i < n; i++)
    {
        ptr[i] = byte;
    }

    return dst;
}

char *my_strtok_r(char *str,
                  char delim,
                  char **saveptr)
{
    if (!str || !saveptr)
        return NULL;

    while (str)
    {
        char c = str;
        if (c == delim)
        {
            if ((str + 1) != '\0' && isalpha(str + 1))
            {
                *saveptr = str + 1;
                return &str;
            }
            else
                *saveptr = NULL;
        }

        str++;
    }

    return NULL;
}

typedef struct
{
    uint8_t buf[256];
    volatile uint32_t head; /* written by consumer   */
    volatile uint32_t tail; /* written by producer   */
    uint32_t mask;          /* size - 1              */
} IsrRingBuf;

int irb_write(IsrRingBuf *rb, uint8_t byte) /* ISR  */
{
    if (!rb)
        return -1;

    if (((rb->tail + 1) & rb->mask) == rb->head)
        return 0;

    rb->buf[rb->tail] = byte;

    __asm__ volatile("" ::: "memory");

    rb->tail = (rb->tail + 1) & rb->mask;

    return 1;
}

// why no mutex, because spsc and diff indices access at a time
// use volatile, so that head and tail dont get cached
// barrier -> so that isr could write & publish new tail
// Because once tail advances, consumer is allowed to read that slot.

int irb_read(IsrRingBuf *rb, uint8_t *out) /* main */
{
    if (!rb || !out)
        return -1;

    if (rb->head == rb->tail)
        return -1;

    *out = rb->buf[rb->head];

    __asm__ volatile("" ::: "memory");

    rb->head = (rb->head + 1) & rb->mask;

    return 1;
}

/***
A mutex in ISR is usually wrong because:
ISR must be fast
ISR cannot safely block
locking in ISR can deadlock or destroy latency
the whole point of this pattern is deterministic lock-free communication
 */

typedef struct
{
    int data;
    Node *next;
} Node;

void ll_insert_head(Node **head, int val)
{
    if (!head || *head == NULL)
        return;

    Node *new_node = (Node *)malloc(sizeof(Node));
    if (new_node == NULL)
        return;
    new_node->data = val;
    new_node->next = NULL;

    new_node->next = *head;
    *head = new_node;

    return;
}
void ll_delete_val(Node **head, int val)
{
    if (!head || *head == NULL)
        return;

    Node *temp = *head;

    while (temp->next->data != val)
    {
        temp = temp->next;
    }

    Node *del = temp->next;
    temp->next = del->next;

    free(del);
    del = NULL;

    return;
}

#include <stdint.h>
#include <stddef.h>

#define MY_OFFSETOF(type, member) \
    ((size_t)&(((type *)0)->member))

#define MY_CONTAINER_OF(ptr, type, member) \
    ((type *)((uint8_t *)(ptr) - MY_OFFSETOF(type, member)))

typedef struct
{
    int x;
    int y;
} Point;

int main(void)
{
    Point pt;
    Point *base;
    int *p;

    pt.x = 11;
    pt.y = 22;

    p = &pt.y;
    base = MY_CONTAINER_OF(p, Point, y);

    /* base == &pt */
    return 0;
}

typedef struct
{
    uint32_t data;
    Node_lf *next;
} Node_lf;

typedef struct
{
    _Atomic(Node_lf *) top;
} stack_lf;

/**
 * Threads do not “take turns” with a lock.
Instead, they race safely:

one wins the CAS

losers retry

That is lock-free behavior
 */

void lfs_init(stack_lf *s)
{
    if (s == NULL)
        return;

    s->top = NULL; // this has to be atomic

    atomic_init(&s->top, NULL);
}

/**
 * compare_exchange(top, expected=old_top, desired=node)

means:

“Set top = node, but only if top is still old_top.”

If no one changed stack in between, CAS succeeds.

If another thread pushed or popped in the meantime, CAS fails, and we retry with the new observed top.
 */

void lfs_push(stack_lf *s, Node_lf *node)
{
    if (s == NULL || node == NULL)
        return;

    Node_lf *new_node;

    do
    {
        new_node = atomic_load_explicit(&s->top, memory_order_acq_rel);
        node->next = new_node;
    } while (!atomic_compare_exchange_strong_explicit());
}

#define STACK_SIZE 512
#define ERROR 0xDEADBEEFu

typedef struct
{
    uint32_t mem[STACK_SIZE];
    size_t size;
} stack;

void stack_init(stack *s)
{
    if (s == NULL)
        return;

    for (size_t i = 0; i < STACK_SIZE; i++)
    {
        s->mem[i] = ERROR;
    }

    s->size = STACK_SIZE;

    return;
}

int stack_check(const stack *s)
{
    if (s == NULL)
        return -1;

    if (s->size == 0 || s->size > STACK_SIZE)
        return -1;

    if (s->mem[0] != ERROR)
        return 0;

    return 1;
}

int stack_hwm(const stack *s)
{
    if (s == NULL)
        return 1;

    if (s->size == 0)
        return 2;

    if (s->size > STACK_SIZE)
        return 3;

    for (size_t i = 0; i < STACK_SIZE; i++)
    {
        if (s->mem[i] != ERROR)
            return (size_t)(s->size - i); // if its not error , then it means we have accessed and over wirte it, so reduce size - 1
    }
}

void crc32_init_table(uint32_t table[256]);

uint32_t crc32_compute(const uint8_t *buf,
                       size_t len,
                       uint32_t init,
                       const uint32_t table[256])
{
    if (!buf)
        return 1;

    if (table == NULL)
        return 2;

    uint32_t out = init;

    for (size_t i = 0; i < len; i++)
    {
        uint8_t id = (uint8_t)((out ^ buf[i]) & 0xFFu);

        out >>= 8;
        out ^= table[id];
    }

    // basically here we could be given any algo to implement, ask clarifying questions
}

typedef void (*wdt_handler)(uint8_t task_id);

typedef struct
{
    uint8_t registered;
    uint8_t kicked;

    wdt_handler wdt;
} soft_wdt;

void wdt_init(soft_wdt *s, wdt_handler w) // struct pointer and callback
{
    if (!s)
        return;

    s->registered = 0u;
    s->kicked = 0u;
    s->wdt = w;
}

void wdt_register(soft_wdt *w, uint8_t tid)
{
    if (w == NULL)
        return;

    uint8_t mask = (1u << tid);
    w->registered |= mask;
    // new task is not kicked yet, so clear that bit

    w->kicked &= ~(mask);
}

void wdt_kick(soft_wdt *w, uint8_t tid)
{
    if (w == NULL)
        return 0;

    uint8_t mask = (1u << 8);

    // check if its registered or not

    if (w->registered & mask)
    {
        w->kicked |= mask;
    }
    else
    {
        return;
    }

    return;
}

uint32_t bin_to_gray(uint32_t num)
{
    uint32_t out;
    out = num ^ (num >> 1);

    return out;
}

uint32_t gray_to_bin(uint32_t gray)
{
    gray ^= (gray >> 1);
    gray ^= (gray >> 2);
    gray ^= (gray >> 4);
    gray ^= (gray >> 8);
    gray ^= (gray >> 16);

    return gray;
}

#include <stdint.h>

typedef struct
{
    uint32_t tokens;    /* current token count   */
    uint32_t capacity;  /* max tokens            */
    uint32_t rate;      /* tokens added per tick */
    uint32_t last_tick; /* last refill tick      */
} TokenBucket;

void token_bucket_init(TokenBucket *tb,
                       uint32_t capacity,
                       uint32_t rate)
{
    if (tb == NULL)
    {
        return;
    }

    tb->capacity = capacity;
    tb->rate = rate;
    tb->tokens = capacity;
    tb->last_tick = 0u;
}

int token_bucket_consume(TokenBucket *tb,
                         uint32_t now_tick)
{
    uint32_t elapsed;
    uint32_t add;

    if (tb == NULL)
    {
        return 0;
    }

    elapsed = now_tick - tb->last_tick;
    if (elapsed > 0u)
    {
        add = elapsed * tb->rate;

        if (add >= (tb->capacity - tb->tokens))
        {
            tb->tokens = tb->capacity;
        }
        else
        {
            tb->tokens += add;
        }

        tb->last_tick = now_tick;
    }

    if (tb->tokens == 0u)
    {
        return 0;
    }

    tb->tokens--;
    return 1;
}

uint32_t next_pow2(uint32_t x)
{
    if (x == 0u)
    {
        return 1u;
    }

    x--;

    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;

    x++;

    /* Overflow case:
       for inputs > 0x80000000, result would be 2^32, not representable */
    if (x == 0u)
    {
        return 0u;
    }

    return x;
}

typedef union
{
    uint32_t reg;
    uint8_t b[4];
} reg;

void main()
{
    reg r;
    r.reg = 0x1234abcdu;

    printf("%02x/t", r.b[0]);
}
