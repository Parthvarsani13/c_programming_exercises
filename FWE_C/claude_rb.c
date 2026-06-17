#include "header.h"

typedef struct node
{
    uint8_t *buf;
    size_t head;
    size_t tail;
    size_t count;
    size_t capacity;
    pthread_mutex_t lock;
} ring_buf_t;

int rb_init(ring_buf_t *rb, size_t capacity)
{
    if(!rb)
        return -1;

    rb->buf = malloc(sizeof(uint8_t) * capacity);
    if (!rb->buf) return -1;

    rb->capacity = capacity;
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;

    pthread_mutex_init(&rb->lock, NULL);

    return 0;
}

// pthread_mutex_lock(&rb->lock);
// pthread_mutex_unlock(&rb->lock);

int rb_write(ring_buf_t *rb, uint8_t data)
{
    if(!rb)
        return 0;
        
    pthread_mutex_lock(&rb->lock);
    // check if its full first
    if(rb->head + 1 == rb->tail)
    {
        pthread_mutex_unlock(&rb->lock);
        return -1;
    }
    // if not then write it
    rb->buf[rb->head] = data;
    
    // now wrap around and increase head ptr
    rb->head = (rb->head + 1) % rb->capacity;
    rb->count++;
    pthread_mutex_unlock(&rb->lock);

    return 0;   // on success
}

// returns 0 on success, -1 if empty
int rb_read(ring_buf_t *rb, uint8_t *data)
{
    pthread_mutex_lock(&rb->lock);
    // check if its empty first
    if(rb->head == rb->tail)
    {
        pthread_mutex_unlock(&rb->lock);
        return -1;
    }

    // read the buf now
    *data = rb->buf[rb->tail];
    pthread_mutex_unlock(&rb->lock);

    // now wrap around and increase head ptr
    rb->tail = (rb->tail + 1) % rb->capacity;
    rb->count--;

    return 0;
}

bool rb_is_full(const ring_buf_t *rb)
{
    if(rb->head + 1 == rb->tail)
        return true;
    else
        return false;
}

bool rb_is_empty(const ring_buf_t *rb)
{
    if(rb->head == rb->tail)
        return true;
    else
        return false;
}

// number of items currently stored
size_t rb_count(const ring_buf_t *rb)
{
    return rb->capacity;
}