#include "header.h"

void reverse_str(char *s)
{
    if (s == NULL)
    {
        return;
    }

    char *str_len = s;

    size_t strlen = 0;
    while (str_len)
    {
        str_len++;
        strlen++;
    }

    char *last_ele = s + strlen - 1;

    while (s)
    {
        char temp = *s;
        *s = *last_ele;
        *last_ele = temp;

        s++;
        last_ele--;
    }

    return;
}

int my_strlen(const char *str)
{
    if (str == NULL)
    {
        return 0u;
    }

    char *temp = str; // storing the address

    while (str)
    {
        str++;
    }

    return ((unsigned char *)str - (unsigned char *)temp);
}

char *my_strcpy(char *dst, const char *src)
{
    if (src == NULL || dst == NULL)
    {
        return NULL;
    }

    char *d = dst; // store the pointer

    while (*dst++ == *src++)
        ;

    return d;
}

char *my_strstr(const char *haystack, const char *needle)
{
    // come back later
}

int is_power_of_2(unsigned int n)
{
    if (n && !(n & (n - 1)))
        return 1;

    return 0;
}

int popcount(unsigned int n)
{
    int counter = 0;

    while (n)
    {
        n = n & (n - 1);
        counter++;
    }

    return counter;
}

void xor_swap(int *a, int *b)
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

int find_single(int *arr, int n)
{
    if (arr == NULL)
    {
        return 1;
    }

    int output = 0;

    while (n--)
    {
        output ^= *arr++;
    }

    return output;
}

struct s
{
    char a;
    int b;
    char c;
};

// size of struct is ( (1 + 3) + (4) + (1 + 3)  ) = 12 bytes

#define container_of(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))

// we will do this later

int is_little_endian(void)
{
    int a = 1;

    if (*(char *)&a)
        return 1;

    return 0;
}

int my_atoi(const char *s)
{
    if (s == NULL)
    {
        return 1;
    }

    while (*s == ' ')
        s++;

    int sign = 1;

    if (*s == '+')
        sign = 1;
    else if (*s == '-')
        sign = -1;

    s++;

    long int result = 0;

    while (s)
    {
        result = ((result * 10) + (*s - '0'));

        if ((sign * result) > INT_MAX)
            return INT_MAX;
        else if ((sign * result) < INT_MIN)
            return INT_MIN;

        s++;
    }

    return (int)(sign * result);
}

typedef struct node
{
    int val;
    struct node *next;
} node;

void insert_head(struct node **head, int val)
{
    if (*head == NULL || head == NULL)
    {
        return;
    }

    struct node *temp = (node *)malloc(sizeof(node) * 1);

    if (temp == NULL)
    {
        return;
    }

    temp->val = val;
    temp->next = NULL;

    *head = temp;

    return;
}

void delete_val(struct node **head, int val)
{
    if (*head == NULL)
    {
        return;
    }

    node *temp = *head;

    while (temp->next->val != val)
    {
        temp = temp->next;
    }

    node *del = temp->next;
    temp->next = del->next;

    free(del);

    del = NULL;

    return;
}

struct node *reverse_list(struct node *head)
{
    if (head == NULL)
    {
        return NULL;
    }

    if (head->next == NULL)
    {
        return head;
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

int has_cycle(struct node *head)
{
    if (head == NULL || head->next == NULL)
    {
        return 0;
    }

    node *slow = head, *fast = head;

    while (fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
        {
            return 1;
        }
    }

    return 0;
}

#define BUF_SIZE 8

typedef struct node
{
    uint8_t data[BUF_SIZE];

    volatile uint8_t head;
    volatile uint8_t tail;

    volatile uint8_t count;

} ring_buf_t;

int rb_put(ring_buf_t *rb, uint8_t byte)
{
    if (rb == NULL)
    {
        return 1;
    }

    uint8_t limit_checker = 0;
    limit_checker = (rb->head + 1) & (BUF_SIZE - 1);

    if (limit_checker == rb->tail)
    {
        return 2;
    }

    rb->data[rb->head] = byte;

    // smb() - sync

    rb->head = limit_checker;
    rb->count++;

    return 0;
}

int rb_get(ring_buf_t *rb, uint8_t *byte)
{

    if (rb == NULL)
    {
        return 1;
    }

    uint8_t limit_checker = 0;
    limit_checker = (rb->tail + 1) & (BUF_SIZE - 1);

    if (rb->head == rb->tail)
    {
        return 2;
    }

    // rmb() - sync

    *byte = rb->data[rb->tail];
    rb->tail = limit_checker;
    rb->count--;

    return 0;
}

volatile int sensor_value; // bug here

void ADC_IRQHandler(void)
{
    sensor_value = read_adc();
}

void main_loop(void)
{
    while (1)
        process(sensor_value);
}

// handler_fn table[ST_MAX][EV_MAX];
// state_t dispatch(state_t cur, event_t ev) { return table[cur][ev](); }

// lets do it later

int is_palindrome(const char *s)
{
    if (s == NULL)
    {
        return 1;
    }

    char *temp = s + my_strlen(s) - 1;

    while (s)
    {
        if (*s != *temp)
        {
            return 1;
        }

        s++;
        temp--;
    }

    return 0;
}

void remove_dupes(char *s)
{
    char freq[256] = {0};

    if (s == NULL)
    {
        return NULL;
    }

    while (s)
    {
        freq[*s]++;

        if (freq[*s] > 1)
        {
            return;
        }

        s++;
    }
}

void find_min_max(int *arr, int n, int *min, int *max)
{
    if (arr == NULL || min == NULL || max == NULL)
    {
        return;
    }

    int min = arr[0];
    int max = arr[0];

    for (size_t i = 1; i < n; i++)
    {
        if (arr[i] < min)
            min = arr[i];

        if (arr[i] > max)
            max = arr[i];
    }

    *min = min;
    *max = max;

    return;
}

void rotate_left(int *arr, int n, int k)
{
    if (arr == NULL)
    {
        return;
    }

    for (size_t i = 0; i < n; i++)
    {
        int temp = arr[i];
        arr[i] = arr[n - i - 1];
        arr[n - i - 1] = temp;
    }

    for (size_t i = 0; i < k - 1; i++)
    {
        int temp = arr[i];
        arr[i] = arr[n - i - 1];
        arr[n - i - 1] = temp;
    }

    for (size_t i = k; i < n; i++)
    {
        int temp = arr[i];
        arr[i] = arr[n - i - 1];
        arr[n - i - 1] = temp;
    }

    return;
}

void merge_sorted(int *a, int na, int *b, int nb, int *out)
{
    if (a == NULL || b == NULL || out == NULL)
    {
        return;
    }

    int i = 0, j = 0, k = 0;

    while (i < na && j < nb)
    {
        if (a[i] <= b[i])
        {
            out[k++] = a[i++];
        }
        else
        {
            out[k++] = b[j++];
        }
    }

    while (i < na)
    {
        out[k++] = a[i++];
    }

    while (j < nb)
    {
        out[k++] = b[j++];
    }

    return;
}

char first_unique(char *s)
{
    bool seen[26] = {false};
    int write_index = 0;

    for (size_t i = 0; s[i] != '\0'; i++)
    {
        char c = s[i];
        if (!seen[c])
        {
            seen[c] = true;
            s[write_index++] = s[i];
        }
    }
    s[write_index] = '\0';
}

int is_anagram(const char *a, const char *b)
{
    if (a == NULL || b == NULL)
    {
        return 1;
    }

    char freq[256] = {0};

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

    for (size_t i = 0; i < 256; i++)
    {
        if (freq[i] != 0)
        {
            return 2;
        }
    }

    return 0;
}

struct node
{
    int data;
    struct node *next;
};

struct node *find_middle(struct node *head)
{
    if (head == NULL)
    {
        return NULL;
    }

    struct node *slow = head, *fast = head;

    while (fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;
}

struct node *merge_lists(struct node *a, struct node *b)
{
    if (a == NULL)
    {
        return b;
    }

    if (b == NULL)
    {
        return a;
    }

    struct node dummy = {0, NULL};

    struct node *temp = &dummy;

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
    }

    if (a == NULL)
    {
        temp->next = b;
    }
    else if (b == NULL)
    {
        temp->next = a;
    }

    return &dummy.next;
}

int is_num_palindrome(int n)
{
    if (n == 0 || n == 1)
    {
        return 1;
    }

    int rev_num = 0;

    while (n)
    {
        rev_num = (rev_num * 10) + (n % 10);
        n /= 10;
    }

    if (n - rev_num)
    {
        return 1;
    }

    return 0;
}

int is_all_digits(const char *s)
{
    if (s == NULL)
    {
        return 0;
    }

    for (size_t i = 0; s[i] != '\0'; i++)
    {
        if (s[i] <= '0' && s[i] >= '9')
        {
            return 0;
        }
    }

    return 1;
}

void find_pairs(int *arr, int n, int target)
{
    if (arr == NULL)
    {
        return;
    }

    for (size_t i = 0; i < n; i++)
    {
    }

    // do it later
}

int second_largest(int *arr, int n)
{
    if (n < 2)
        return INT_MIN;

    int largest = INT_MIN, second = INT_MIN;

    for (int i = 0; i < n; i++)
    {
        if (arr[i] > largest)
        {
            second = largest;
            largest = arr[i];
        }
        else if (arr[i] > second && arr[i] != largest)
        {
            second = arr[i];
        }
    }
    return second;
}

int is_leap_year(int year)
{
    if ((year % 4) == 0)
    {
        if ((year % 100) == 0)
        {
            if ((year % 400) == 0)
            {
                return 1;
            }
        }
    }

    return 0;
}

int count_vowels(const char *s)
{
    if (s == NULL)
    {
        return 0;
    }

    int counter = 0;

    for (size_t i = 0; s[i] != '\0'; i++)
    {
        if (s[i] == 'a' || s[i] == 'e' || s[i] == 'i' || s[i] == 'o' || s[i] == 'u')
        {
            counter++;
        }
    }

    return counter;
}

int max_consecutive_ones(int *arr, int n)
{
    int current = 0, best = 0;

    for (int i = 0; i < n; i++)
    {
        if (arr[i] == 1)
        {
            current++;
            if (current > best)
                best = current;
        }
        else
        {
            current = 0;
        }
    }
    return best;
}

void *my_memset(void *ptr, int value, size_t n)
{
    if (ptr == NULL)
    {
        return;
    }

    int *d = (int *)ptr;

    for (size_t i = 0; i < n; i++)
    {
        d[i] = value;
    }

    return;
}

int is_valid_int(const char *s)
{
    if (s == NULL)
    {
        return 1;
    }

    char *temp = s;
    while (*s)
    {
        if (*s <= '0' || *s >= '9')
        {
            return 2;
        }
    }

    return 0;
}

int find_missing(int *arr, int n)
{
    if (arr == NULL)
    {
        return 1;
    }

    int sum = ((n) & (n + 1)) / 2;

    for (size_t i = 0; i < n; i++)
    {
        sum -= arr[i];
    }

    return sum;
}

char *my_strchr(const char *s, int c)
{
    if (s == NULL)
    {
        return NULL;
    }

    int counter = 0;

    for (size_t i = 0; s[i] != '\0'; i++)
    {
        if (*s == (char)c)
        {
            counter++;
        }
    }

    return NULL;
}

void move_zeros_to_end(int *arr, int n)
{
    if (arr == NULL)
    {
        return;
    }

    int write = 0;

    for (size_t i = 0; i < n; i++)
    {
        if (arr[i] != 0)
        {
            arr[write++] = arr[i];
        }
    }

    for (size_t i = write; i < n; i++)
    {
        arr[write] = 0;
    }

    return;
}

int my_memcmp(const void *a, const void *b, size_t n)
{
    if (a == NULL || b == NULL)
    {
        return 1;
    }

    char *p = (char *)a;
    char *q = (char *)b;

    for (size_t i = 0; i < n; i++)
    {
        if (p[i] != q[i])
        {
            return (unsigned char *)p - (unsigned char *)q;
        }
    }

    return 0;
}

int count_words(const char *s)
{
    if (s == NULL)
    {
        return 1;
    }

    int counter = 0;

    while (s)
    {
        if (*s == ' ')
        {
            counter++;
        }
        s++;
    }

    return counter;
}

int count_occurrences(int *arr, int n, int target)
{
    if (arr == NULL)
    {
        return 1;
    }

    int l = 0;
    int r = n - 1;

    int counter = 0;

    while (l < r)
    {
        int sum = (arr[l] + arr[r]);

        if (sum == target)
        {
            counter++;
        }
        else if (sum < target)
        {
            l++;
        }
        else
        {
            r--;
        }
    }

    return counter;
}

int hex_char_to_int(char c)
{
    return (c - '0');
}

int is_even(int n)
{
    if (n & 1u)
    {
        return 0;
    }

    return 1;
}

void func(void)
{
    int a = 5;
    int *p = &a;
    int **pp = &p;
    printf("%d\n", **pp);

    // 5
}

char *get_buffer(void)
{
    char buf[20] = "hello";
    return buf;

    // local buf, freed pointer, garbage value, make it static
}

