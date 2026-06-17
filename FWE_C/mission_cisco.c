#include "header.h"

// pending problems
// find max/min in one iteration

// rev an array
void reverse_array(uint8_t *arr, size_t arrSize)
{
    if (arr == NULL)
    {
        return;
    }
    else
    {
        uint8_t lo = 0;
        uint8_t hi = arrSize - 1;

        while (lo < hi)
        {
            uint8_t temp = arr[lo];
            arr[lo] = arr[hi];
            arr[hi] = temp;

            lo++;
            hi--;
        }

        return;
    }
}

void two_sum(uint8_t *arr, size_t arrSize, uint8_t *a, uint8_t *b, uint8_t target)
{
    if (arr == NULL || arrSize == 0u)
    {
        return;
    }

    if (a == NULL || b == NULL)
    {
        return;
    }

    uint8_t lo = 0;
    uint8_t hi = arrSize - 1;

    while (lo < hi)
    {
        if (arr[lo] + arr[hi] == target)
        {
            *a = arr[lo];
            *b = arr[hi];
        }
        else if (arr[lo] + arr[hi] < target)
        {
            lo++;
        }
        else
        {
            hi--;
        }
    }

    return;
}

// move zero to end

void reorganise_arr(uint8_t *arr, size_t arrSize)
{
    uint8_t write = 0;

    for (size_t i = 0; i < arrSize; i++)
    {
        if (arr[i] != 0)
        {
            arr[write++] = arr[i];
        }
    }

    while (write < arrSize)
    {
        arr[write++] = 0;
    }

    return;
}

// rotate array by k position

void rev_arr(uint8_t *arr, uint8_t lo, uint8_t hi)
{
    if (arr == NULL)
    {
        return;
    }

    if (lo == hi)
    {
        return;
    }

    for (size_t i = lo; i < hi; i++)
    {
        uint8_t t = arr[lo];
        arr[lo] = arr[hi];
        arr[hi] = t;
    }

    return;
}

void rotate_arr_by_k(uint8_t *arr, size_t arrSize, uint8_t k)
{
    if (arr == NULL || arrSize == 0)
    {
        return;
    }

    if (k == 0)
    {
        return;
    }

    rev_arr(arr, 0, arrSize);
    rev_arr(arr, 0, k);
    rev_arr(arr, k, arrSize);

    return;
}

// find one dup

uint8_t dup_in_arr(uint8_t *arr, size_t arrSize)
{
    if (arr == NULL || arrSize == 0u)
    {
        return 0u;
    }

    uint8_t xor_ele = 0;

    for (size_t i = 0; i < arrSize; i++)
    {
        xor_ele ^= arr[i];
    }

    return xor_ele;
}

// merge 2 sorted array

void merge_sorted_arr(uint8_t *main_arr, size_t arrSize, uint8_t *arr_b, size_t arrSize_b)
{
    if (main_arr == NULL || arr_b == NULL)
    {
        return; // rest error cases
    }

    uint8_t i = arrSize - 1;
    uint8_t j = arrSize_b - 1;
    uint8_t k = arrSize + arrSize_b - 1;

    while (i >= 0 && j >= 0)
    {
        main_arr[k--] = (main_arr[i] <= arr_b[j]) ? main_arr[i--] : arr_b[j--];
    }

    while (j >= 0)
    {
        main_arr[k--] = arr_b[j--];
    }

    return;
}

// find missing number in array

uint8_t missing_num_in_arr(uint8_t *arr, size_t arrSize)
{
    uint8_t output = 0;

    for (size_t i = 1; i <= arrSize + 1; i++)
    {
        output ^= i;
    }

    for (size_t i = 0; i < arrSize; i++)
    {
        output ^= arr[i];
    }

    return output;
}

// remove duplicate

uint8_t rmv_dup_ele_arr(uint8_t *arr, size_t arrSize)
{
    if (arr == NULL || arrSize == 0u)
    {
        return;
    }

    uint8_t write = 0;

    for (size_t i = 1; i < arrSize; i++)
    {
        if (arr[i] != arr[i + 1])
        {
            arr[write++] = arr[i];
        }
    }

    return write;
}

typedef struct node
{
    uint8_t data;
    struct node *next;
} node;

node *rev_ll(node *head)
{
    if (head == NULL)
    {
        return NULL;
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

    return prev;
}

bool is_cycle_detected(node *head)
{
    if (head == NULL || head->next == NULL)
    {
        return false;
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

node *middle_node(node *head)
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
    }

    return slow;
}

node *merge_2_sorted_ll(node *a, node *b)
{
    if (a == NULL)
    {
        return b;
    }
    else if (b == NULL)
    {
        return a;
    }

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

    if (m != NULL)
    {
        temp->next = m;
    }
    else if (n != NULL)
    {
        temp->next = n;
    }

    return dummy.next;
}

node *rmv_nth_node(node *head, uint8_t n)
{
    if (head == NULL || n == 0u)
    {
        return head;
    }

    node *temp = head;

    for (uint8_t i = 0; i < n; i++)
    {
        temp = temp->next;
    }

    node *del = temp->next;
    temp->next = del->next;
    free(del);

    return head;
}

node *intersection(node *a, node *b)
{
    if (a == NULL || b == NULL)
    {
        return NULL;
    }

    node *m = a;
    node *n = b;

    while (m != n)
    {
        m = m->next;
        n = n->next;
    }

    return m;
}

bool is_palindrome(node *head)
{
    if (head == NULL || head->next == NULL)
    {
        return false;
    }

    node *temp = head;

    node *curr = head, *prev = NULL, *Next = NULL;
    while (curr)
    {
        Next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = Next;
    }

    // have prev & temp

    while (temp && prev)
    {
        if (temp->data != curr->data)
        {
            return false;
        }
        temp = temp->next;
        prev = prev->next;
    }

    return true;
}

node *add_2_num(node *a, node *b)
{
    if (a == NULL)
    {
        return b;
    }
    else if (b == NULL)
    {
        return a;
    }

    node dummy = {0, NULL};
    node *temp = &dummy;

    uint8_t carry = 0;

    while (a || b || carry)
    {
        uint8_t s = carry;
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

// count set_bits
uint8_t count_bits(uint32_t num)
{
    uint8_t counter = 0;

    while (num & (num - 1))
    {
        counter++;
    }

    return counter;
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

