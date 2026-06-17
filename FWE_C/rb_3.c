#include "header.h"

typedef struct
{
    uint8_t *buf;
    size_t cap; // >1
    size_t head;
    size_t tail;
} rb_t;

bool rb_pop(rb_t *rb, uint8_t *out)
{
    // pop means we need to read the data
    // check if rb exists

    if (!rb)
        return false;

    // check if out buf is valid or garbage

    if (!out)
        return false;

    // now we want to read data but check if buf is there or its empty
    if (rb->head == rb->tail)
        return false;
    // i am assuming that full comparision is oof tail and head + 1,
    // hence we wont have mismatch here

    // lets say buf is noot empty , so now read it, where tail is pointing
    *out = rb->buf[rb->tail];

    // as we read so not we increase the pointer , wrap around , ofcourse

    rb->tail = (rb->tail + 1) % rb->cap;
    // assuming the cap is kind of total size,

    return true;
}

typedef struct Node
{
    int v;
    struct Node *next;
} Node;

Node *merge_sorted(Node *a, Node *b)
{
    // return type calle pointer, so thatss good, make progress on copy pointer , return it to main pointer, so eventually changes
    //  will occur on it.

    // check argument
    // if 1 node is null just return the other , no pint of returning other.

    if (!a)
        return b;
    if (!b)
        return a;

    // now we ll merge it.
    // lets take dummy node

    Node dummy;
    dummy.next = NULL;
    Node *temp = &dummy;

    // ascending order, so lower will be first
    while (a && b)
    {
        if (a->v < b->v)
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

typedef struct
{
    uint32_t bytes;
    uint32_t frames;
    size_t maxlen;
} stats_t;

typedef void (*frame_cb_t)(void *ctx, const uint8_t *frame, size_t len);

static void stats_cb(void *ctx, const uint8_t *frame, size_t len)
{
    // frame is passed, do ops on it
    (void)frame;

    stats_t *st = (stats_t *)ctx;
    st->frames += 1;
    st->bytes += (uint32_t)len;
}

static void maxlen_cb(void *ctx, const uint8_t *frame, size_t len)
{
    (void)frame;

    if (!ctx)
        return;

    size_t *maxp = (size_t *)ctx;
    if (len > *maxp)
        *maxp = len;
}

void feed_frames(const uint8_t *const *frames, const size_t *lens, size_t n,
                 frame_cb_t cb, void *ctx)
{
    if (!frames || !lens || !ctx)
        return;

    for (size_t i = 0; i < n; i++)
    {
        const uint8_t *f = frames[i];
        size_t len = lens[i];

        if (!f)
            continue;    // policy: skip NULL frames
        cb(ctx, f, len); // CALL THE FUNCTION POINTER
    }
}

#define MAX


int cnt_max_hash(int arr[], int n)
{
    
    int max = arr[0];
    int cnt[max];
    for(int i = 0;i < n; i++)
    {
        if(arr[i] > max)
            max = arr[i];
        
        cnt[arr[i]]++;
    }

    for(int i =0; i< max; i++)
    {
        if(cnt[i] == 1)
            return cnt[i];
    }

    return -1;
}