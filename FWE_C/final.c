#include "header.h"

// rev the linked list

typedef struct
{
    int data;
    Node *next;
} Node;

Node *rev_ll(Node *head)
{
    if (head == NULL)
        return NULL;

    if (head->next == NULL)
        return head;

    Node *prev = NULL;
    Node *curr = head;
    Node *Next = NULL;

    while (curr)
    {
        Next = curr->next;
        curr->next = prev;

        prev = curr;
        curr = Next;
    }

    return prev;
}

bool has_cycle(Node *head)
{
    if (head == NULL)
        return false;

    Node *slow = head;
    Node *fast = head;

    while (fast->next && fast)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
            return true;
    }

    return false;
}

#define CB_SIZE 8

typedef struct
{
    uint8_t *buf[CB_SIZE];
    uint8_t head, tail;
} queue_t;

static size_t rb_next(size_t i)
{
    return ((i + 1u) & (CB_SIZE - 1));
}

bool is_empty(queue_t *q)
{
    return (q->head == q->tail);
}

bool is_full(queue_t *q)
{
    return (rb_next(q->head) == q->tail);
}

int rb_push(queue_t *q, int val)
{
    if (q == NULL)
        return -1;

    if (is_full(q))
        return -1;

    q->buf[q->head] = val;
    q->head = rb_next(q->head);

    return 0;
}

int rb_pop(queue_t *q, int *out)
{
    if (!q || !out)
        return -1;

    if (is_empty(q))
        return -1;

    *out = q->buf[q->tail];
    q->tail = rb_next(q->tail);

    return 0;
}

int parse_tlv(const uint8_t *buf, size_t len)
{
    if (!buf)
        return 1;

    size_t pos = 0;

    while (pos + 2 < len)
    {
        uint8_t tid = buf[0];
        uint8_t tlen = buf[1];

        pos += 2;

        if (pos + tlen > len)
            return 2;

        const uint8_t *val = &buf[pos];

        // process the data
        // do what you want

        pos += tlen;
    }

    return 0;
}
