#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

bool update_kth_bit_u32(uint32_t x, uint8_t k, uint8_t v, uint32_t *out)
{
    if (!out)
        return false;

    if (k > 31)
        return false;

    if (v != 0 || v != 1)
        return false;

    if (v == 1)
    {
        *out = (x | (1u << k));
    }
    else if (v == 0)
    {
        *out = (x & ~(1u << k));
    }
    return true;
}

typedef struct Node
{
    int val;
    struct Node *next;
} Node;

// Removes the N-th node from the end (n >= 1).
// If n is larger than list length, return original head unchanged.
Node *remove_nth_from_end(Node *head, size_t n)
{
    if (!head)
        return NULL;

    if (n < 1)
        return NULL;

    Node dummy;
    Node *temp = &dummy;
    dummy.next = head;

    Node *slow = head;
    Node *fast = head;

    Node *prev = NULL;

    for (int i = 0; i < n && fast != NULL; i++)
    {
        fast = fast->next;
    }

    if (fast == NULL)
        return NULL;

    while (fast != NULL)
    {
        fast = fast->next;
        prev = slow;
        slow = slow->next;
    }

    prev->next = slow->next;
    free(slow);

    return dummy.next;
}

size_t memmove_safe(void *dst, size_t dst_len, const void *src, size_t n)
{
    // arguments validation
    if (!dst || !dst_len)
        return 0;

    if (!src || !n)
        return 0;

    char *d = (char *)dst;
    char *s = (char *)src;

    if (dst_len == n)
        return 0;

    // boundary check for n and dst_len
    size_t copy_to = (dst_len <= n) ? dst_len : n;

    for (int i = 0; i < copy_to; i++)
    {
        d[i] = s[i];
    }

    return copy_to;
}

bool extract_bits_u32(uint32_t x, uint8_t hi, uint8_t lo, uint32_t *out)
{
    if (!out)
        return false;

    // hi lo bounndary check
    if (hi >= 32 || lo >= 32)
        return false;

    uint32_t mask = ((1u << (hi - lo + 1)) - 1) & 0xFFFFFFFFu;

    *out = (x & mask);
}

Node *get_intersection_node(Node *a, Node *b)
{
    if (!a || !b)
        return NULL;

    Node *t1 = a;
    Node *t2 = b;

    size_t len_a;
    size_t len_b;

    while (a != NULL)
    {
        len_a++;
        a = a->next;
    }

    while (b != NULL)
    {
        len_b++;
        b = b->next;
    }

    if (len_a == len_b)
    {
        while (t1 != NULL && t2 != NULL)
        {
            if (t1 == t2)
                return t1;

            t1 = t1->next;
            t2 = t2->next;
        }

        if (t1 == NULL || t2 == NULL)
            return NULL;
    }
    else if (len_a != len_b)
    {
        if (len_a > len_b)
        {
            size_t dist = len_a - len_b;

            for (int i = 0; i < dist; i++)
            {
                t1 = t1->next;
            }

            while (t1 != NULL && t2 != NULL)
            {
                if (t1 == t2)
                    return t1;

                t1 = t1->next;
                t2 = t2->next;
            }

            if (t1 == NULL || t2 == NULL)
                return NULL;
        }
        else if (len_b > len_a)
        {
            size_t dist = len_b - len_a;

            for (int i = 0; i < dist; i++)
            {
                t2 = t2->next;
            }
            while (t1 != NULL && t2 != NULL)
            {
                if (t1 == t2)
                    return t1;

                t1 = t1->next;
                t2 = t2->next;
            }

            if (t1 == NULL || t2 == NULL)
                return NULL;
        }
    }

    return NULL;
}

size_t strlcpy_safe(char *dst, const char *src, size_t dst_len)
{
    if (!dst)
        return 0;

    if (!src)
        return 0;

    char *d = dst;
    char *s = (char *)src;

    size_t src_len = 0;

    for (int i = 0; i < dst_len - 1 && src[i] != '\0'; i++)
    {
        dst[i] = src[i];
        src_len;
    }

    if (dst_len != 0)
        return src_len;
    else
    {
        while (*src != '\0')
        {
            src++;
            src_len;
        }

        return src_len;
    }

    return 0;
}

uint8_t popcount_u32(uint32_t x)
{
    if (!x)
        return 0;

    uint8_t count = 0;

    while (x > 0)
    {
        x &= x - 1;
        count++;
    }

    return count;
}

bool is_palindrome_list(Node *head)
{
    if (!head)
        return false;

    Node *head1 = head;

    Node *slow = head;
    Node *fast = head;

    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    Node *temp = NULL;

    if (fast == NULL)
    {
        temp = slow->next;
    }
    else
    {
        temp = slow;
    }

    Node *cur = temp;
    Node *prev = NULL;
    Node *Next = NULL;

    while (cur)
    {
        Next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = Next;
    }

    Node *head2 = prev;

    while (head1 != head2)
    {
        if (head1->val != head2->val)
            return false;

        head1 = head1->next;
        head2 = head2->next;
    }

    return true;
}

#include <stdint.h>
#include <stdbool.h>
#include <limits.h>

bool parse_u32_dec(const char *s, uint32_t *out)
{
    if (!s || !out)
        return false;

    uint32_t res = 0;
    bool started = false;

    const uint32_t max_div_10 = UINT32_MAX / 10u;
    const uint32_t max_mod_10 = UINT32_MAX % 10u;

    while (*s != '\0')
    {
        if (*s >= '0' && *s <= '9')
        {
            started = true;
            uint32_t d = (uint32_t)(*s - '0');

            if (res > max_div_10 || (res == max_div_10 && d > max_mod_10))
            {
                return false; // overflow
            }

            res = res * 10u + d;
        }
        else
        {
            if (started)
                break; // stop at first non-digit after digits began
            // else keep skipping leading junk
        }
        s++;
    }

    if (!started)
        return false;

    *out = res;
    return true;
}

bool has_cycle(Node *head)
{
    if (!head)
        return false;

    Node *slow = head;
    Node *fast = head;

    while (fast != NULL && fast->next != NULL)
    {
        if (slow == fast)
            return true;

        slow = slow->next;
        fast = fast->next->next;
    }
    return false;
}

size_t memcpy_safe(void *dst, size_t dst_len, const void *src, size_t n)
{
    if (!dst)
        return 0;

    if (!src)
        return 0;

    char *s = (char *)src;
    char *d = (char *)dst;

    if (!n)
        return 0;

    size_t copy_to = (n >= dst_len) ? dst_len : n;

    if (!dst_len)
        return 0;

    for (int i = 0; i < n; i++)
    {
        d[i] = s[i];
    }

    return n;
}

uint32_t ror_u32(uint32_t x, uint8_t r)
{
    if (r > 32)
        r %= 32;

    if (!x)
        return 0;

    return ((x >> r) | (x << 32 - r));
}

Node *merge_two_sorted(Node *a, Node *b)
{
    if (!a || !b)
        return NULL;

    Node dummy;
    Node *temp = &dummy;
    dummy.next = NULL;

    while (a && b)
    {
        if (a->val <= b->val)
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

    if (!a)
        temp->next = b;
    else if (!b)
        temp->next = a;

    return dummy.next;
}

bool is_power_of_two_u32(uint32_t x)
{
    if (!x)
        return false;

    return (!((x) & (x - 1)));
}

size_t strlen_safe(const char *s, size_t max)
{
    char *src = (char *)s;

    if (!src)
        return 0;

    size_t count = 0;

    int i = 0;

    for (; i < max && s[i] != '\0'; i++)
    {
        count++;
    }

    if (s[i] != '\0')
    {
        return max;
    }
    else
    {
        return count;
    }

    return 0;
}

Node *kth_node(Node *from, int k)
{
    while (from && k > 0)
    {
        k--;
        from = from->next;
    }

    return from;
}

Node *reverse_k_group(Node *head, size_t k)
{
    if (!k || !head)
        return NULL;

    Node dummy;
    dummy.next = head;

    Node *group_prev = &dummy;

    for (;;)
    {
        Node *kth = kth_node(group_prev, k);
        if (!k)
            return false;

        Node *group_start = group_prev->next;
        Node *group_next = kth->next;

        Node *prev = group_next;
        Node *curr = group_start;

        while (curr != group_next)
        {
            Node *tmp = curr->next;
            curr->next = prev;
            prev = curr;
            curr = tmp;
        }

        group_prev->next = kth;
        group_prev = group_start;
    }

    return dummy.next;
}

uint8_t reverse_bits_u8(uint8_t x)
{
    if (!x)
        return x;

    uint8_t rev;

    while (x > 0)
    {
        rev <<= 1;
        rev |= (x & 1u);
        x >>= 1;
    }

    return x;
}

Node *rotate_right(Node *head, size_t k)
{
    Node *prev = NULL;
    Node *curr = head;

    Node *temp_head = head;

    Node dummy;
    dummy.next = head;

    if (!head)
        return NULL;

    if (!k)
        return head;

    while (k > 0)
    {
        prev = curr;
        curr = curr->next;
        k--;
    }

    dummy.next = prev->next;
    prev->next = NULL;

    while (curr->next != NULL)
    {
        curr = curr->next;
    }

    curr->next = temp_head;

    return dummy.next;
}

#include <stddef.h>

size_t strlcat_safe(char *dst, const char *src, size_t dst_len)
{
    if (!dst || !src)
        return 0;

    size_t dlen = 0;
    while (dlen < dst_len && dst[dlen] != '\0')
    {
        dlen++;
    }

    size_t slen = 0;
    while (src[slen] != '\0')
    {
        slen++;
    }

    if (dlen == dst_len)
    {
        return dst_len + slen;
    }

    size_t avail = dst_len - dlen - 1; // space for new chars (excluding NUL)
    size_t i = 0;
    while (i < avail && src[i] != '\0')
    {
        dst[dlen + i] = src[i];
        i++;
    }

    dst[dlen + i] = '\0';
    return dlen + slen;
}

uint8_t ctz_u32(uint32_t x)
{
    uint8_t flag = 0;

    while (x)
    {
        x &= x - 1;
        x >>= 1;
        flag++;
    }

    uint8_t k = 0;
    uint8_t no_of_1 = 0;

    while (k != flag)
    {
        if (x & 1u)
            k++;
        x >>= 1;
        no_of_1++;
    }

    return (32 - no_of_1);
}

Node *reorder_list(Node *head)
{
    if (!head)
        return NULL;

    if (head->next == NULL)
        return head;

    // middle and from there reverse
}

const char *strchr_safe(const char *s, char c, size_t max)
{
    if (!s)
        return NULL;

    if (!max)
        return NULL;

    for (int i = 0; i < max && s[i] != '\0'; i++)
    {
        if (s[i] == c)
            return s[i];
    }

    if (*s == '\0' && *s != '\0')
    {
        return NULL;
    }
}

bool update_range_u32(uint32_t x, uint8_t hi, uint8_t lo, uint32_t v, uint32_t *out)
{
    if (!out)
        return false;

    if (hi >= 32 || lo >= 32)
        return false;

    if (!v)
        return false;

    uint32_t width = hi - lo + 1;

    uint32_t mask = (width == 32) ? 0xFFFFFFFFu : ((1u << width) - 1u);

    mask <<= lo;

    uint32_t res = x & ~mask;

    uint32_t v_field = (v & mask) << lo;

    *out = res | v_field;

    return true;
}

Node *cycle_entry(Node *head)
{
    if (!head)
        return NULL;

    Node *slow = head;
    Node *fast = head;

    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next;

        if (slow == fast)
            return slow;
    }

    return false;
}

#include <stddef.h>
#include <stdint.h>

size_t memset_safe(void *dst, size_t dst_len, uint8_t v, size_t n)
{
    if (!dst)
        return 0;

    if (!dst_len)
        return 0;

    if (!n)
        return 0;

    uint8_t *d = (uint8_t *)dst;

    size_t copy_to_byte = (n <= dst_len) ? n : dst_len;

    for (int i = 0; i < copy_to_byte; i++)
    {
        d[i] = v;
    }

    return copy_to_byte;
}

uint8_t parity_u32(uint32_t x)
{
    if (!x)
        return 0;

    uint8_t res = 0;

    for (int i = 0; i < 32; i++)
    {
        res ^= (x & 1u);
    }

    return res;
}

Node *add_two_numbers(Node *a, Node *b)
{
    if (!a)
        return b;

    if (!b)
        return a;

    Node dummy;
    dummy.next = NULL;

    Node *temp = &dummy;

    int carry = 0;

    while (!a && !b)
    {
        int sum = a->val + b->val + carry;

        if (sum < 10)
        {
            temp->val = sum;
            temp->next = a;
            a = a->next;
        }
        else
        {
            carry = sum / 10;
            sum %= 10;

            temp->next = b;
            b = b->next;
        }
        temp = temp->next;
    }

    if (!carry)
    {
        Node *new_node = new(carry);
        temp->next = new_node;
    }

    return dummy.next;
}

size_t memmove_safe(void *dst, size_t dst_len, const void *src, size_t n)
{
    if (!dst)
        return 0;

    if (!n)
        return 0;

    if (!src)
        return 0;

    if (!dst_len)
        return 0;

    size_t copy_to_byte = (n <= dst_len) ? n : dst_len;

    if (copy_to_byte == 0)
        return 0;

    uint8_t *d = (uint8_t *)dst;
    uint8_t *s = (uint8_t *)src;

    if (d > s)
    {
        // backward
        for (int i = copy_to_byte - 1; i > 0; i--)
        {
            d[i] = s[i];
        }
    }
    else
    {
        // forward
        for (int i = 0; i < copy_to_byte; i++)
        {
            d[i] = s[i];
        }
    }

    return copy_to_byte;
}

bool swap_bitfields_u32(uint32_t x, uint8_t p, uint8_t q, uint8_t w, uint32_t *out)
{
    if (!out)
        return false;

    if (!w || p >= 32 || q >= 32)
        return false;

    uint32_t mask = (1u << (p - q + 1)) - 1u;

    uint32_t fp = (x >> p) & mask;
    uint32_t fq = (x << q) & mask;

    uint32_t diff = fp ^ fq;

    x ^= (diff << fp) | (diff >> fq);

    return true;
}

Node *swap_pairs(Node *head)
{
    Node dummy;
    dummy.next = NULL;

    Node *prev = &dummy;
}

uint32_t lowest_set_bit_mask_u32(uint32_t x)
{
    return (x & (uint32_t)(0u - x));
}

Node *delete_duplicates_ii(Node *head)
{
    if (!head)
        return NULL;

    Node dummy;
    dummy.next = NULL;

    Node *prev = &dummy;
    Node *cur = head;

    while (cur != NULL)
    {
        prev = cur;
        cur = cur->next;

        if (cur->val == prev->val)
        {
            prev->next = cur->next;
            // free(cur);
        }
        // cur = cur->next;
    }

    return dummy.next;
}

bool clear_range_u32(uint32_t x, uint8_t hi, uint8_t lo, uint32_t *out)
{
    if (!out || hi >= 32 || lo >= 32)
        return false;

    uint32_t mask = ((1u << (hi - lo + 1)) - 1u) << lo;

    *out = x & ~mask;

    return true;
}

bool itoa_u32(char *dst, size_t dst_len, uint32_t x)
{
}

uint32_t reverse_bits_u32(uint32_t x)
{
    if (!x)
        return 0;

    uint32_t res = 0;

    while (x)
    {
        res <<= 1;
        res |= (x & 1u);
        x >>= 1;
    }

    return res;
}

typedef struct
{
    const char *ptr;
    size_t len;
} slice_t;

bool split_once(const char *s, size_t max, char delim, slice_t *left, slice_t *right)
{
    if (!s || !left || right)
        return false;

    if (!max)
        return false;

    char *src = (char *)s;

    for (int i = 0; i < max && s[i] != '\0'; i++)
    {
        if (s[i] == delim)
        {
            left->ptr = s;
            left->len = i;

            right->ptr = s + 1 + i;
            right->len = max - (i + 1);

            return true;
        }
    }

    return false;
}

Node *sort_list(Node *head)
{
    if (!head)
    {
        return NULL;
    }
}

bool test_kth_bit_u32(uint32_t x, uint8_t k)
{
    return (x >> k) & 1u;
}

Node *remove_nth_from_end_free(Node *head, size_t n)
{
    Node *slow = head;
    Node *fast = head;

    for (int i = 0; i < n; i++)
    {
        fast = fast->next;
    }

    Node *prev = NULL;

    while (fast != NULL && fast->next != NULL)
    {
        prev = slow;
        slow = slow->next;
        fast = fast->next;
    }

    prev->next = slow->next;
    free(slow);

    return head;
}

uint32_t clear_lowest_set_bit_u32(uint32_t x)
{
    if (!x)
        return 0;

    return (x & (x - 1));
}

int strncmp_safe(const char *a, const char *b, size_t n)
{
    if (!a || !b)
        return 0;

    for (int i = 0; i < n && (a[i] != '\0' || b[i] != '\0'); i++)
    {
        if (a[i] != b[i])
            return (int)a[i] - (int)b[i];
    }

    return 0;
}

bool delete_node_given_ptr(Node *node)
{
    if (!node)
        return false;

    Node dummy;
    dummy.next = NULL;

    Node *temp = &dummy;

    Node *prev = &dummy.next;
    Node *cur = node;

    while (cur != node)
    {
        prev = cur;
        cur = cur->next;
    }

    prev->next = cur->next;
    free(cur);

    return dummy.next;
}

uint8_t lowest_set_bit_index_u32(uint32_t x)
{
    if (!x)
        return 32;

    uint8_t count = 0;

    while (x)
    {
        if (x & 1u)
            return count;

        count++;
    }

    return count;
}

const char *strrchr_safe(const char *s, char c, size_t max)
{
    if (!s)
        return NULL;

    if (!max)
        return NULL;

    const *temp = NULL;

    while (*s)
    {
        if (*s == c)
            temp = s;
    }

    return &temp;
}

Node *delete_duplicates_sorted(Node *head)
{
    if (!head)
        return NULL;

    Node dummy;
    dummy.next = NULL;

    Node *prev = &dummy.next;
    Node *cur = head;

    while (cur && cur->next)
    {
        prev = cur;
        cur = cur->next;

        if (prev->val == cur->val)
        {
            prev->next = cur->next;
        }
    }

    return head;
}

bool set_range_u32(uint32_t x, uint8_t hi, uint8_t lo, uint32_t *out)
{
    if(hi >= 32 || lo >= 32)
        return false;
    
    if(!out)
        return false;

    uint32_t mask = ( ( 1u << (hi - lo + 1)) - 1) << lo;

    *out = (x | mask) ;

    return true;
}

size_t memcpy_safe_strict(void *dst, size_t dst_len, const void *src, size_t n)
{
    if(!dst || !src)
        return  0;

    if(n > dst_len)
        return 0;

    if(n == 0)
        return 0;

    char *s = (char *)src;
    char *d = (char *)dst;

    for(int i = 0; i<n;i++)
    {
        d[i] = s[i];
    }
}

bool toggle_kth_bit_u32(uint32_t x, uint8_t k, uint32_t *out)
{
    if(!out)
        return false;

    if(k >= 32)
        return false;

    *out = (x ^ (1u << k));

    return true;
}

bool startswith(const char *s, const char *prefix)
{
    if(!s || !prefix)
        return false;

    while(*prefix)
    {
        if(*s == '\0')
            return false;

        if(*s != *prefix)
            return false;

        prefix++;
        s++;
    }

    return true;
}

Node *reverse_list(Node *head)
{
    Node *prev= NULL;
    Node *cur = head;
    Node *Next = NULL;

    while(cur)
    {
        Next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = Next;
    }

    return prev;
}

uint32_t rol_u32(uint32_t x, uint8_t r)
{
    if(r >= 32)
        r %= 32;

    return ( (x >> r) | (x << (32 - r)));
}

bool endswith(const char *s, const char *suffix)
{
    if(!s || !suffix)
        return false;

    size_t strlen = 0;

    while(*s)
    {
        strlen++;
        s++;
    }

    for(int i = strlen; i > 0 && suffix[i] != '\0'; i--)
    {
        if(s[i - 1] != suffix[i - 1])
            return false;
    }

    return true;
}

void *malloc_aligned(size_t size, size_t alignment)
{
    if(alignment < sizeof(void *))
        alignment = sizeof(void *);

    if(!size)
        return 0;

    if(alignment & (alignment - 1) != 0)
        return false;

    size_t extra = (alignment - 1) + sizeof(void *);    // padding and for header
    uint8_t *raw = (uint8_t *)malloc(size + extra);

    if(!raw)
        return NULL;

    uintptr_t p = (uintptr_t)raw + sizeof(void *);
    uintptr_t aligned = (uintptr_t)(p + (alignment - 1)) & ~(uintptr_t)(alignment - 1);

    ((void **)aligned)[-1] = raw;

    return (void *)aligned;
}

void free_aligned(void *ptr)
{
    if(!ptr)
        return ;

    void *raw = ( (void **)ptr)[-1];
    free(raw);
}