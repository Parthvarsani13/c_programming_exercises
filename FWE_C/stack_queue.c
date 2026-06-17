#include "header.h"
#define SIZE 8

typedef struct node
{
    int data[SIZE];
    int top;
} node;

void init_stack(node *s)
{
    s->top = -1;
}

bool isempty(node *s)
{
    return s->top == -1;
}

bool isFull(node *s)
{
    return s->top == SIZE - 1;
}

void push(node *s, int data)
{
    if (isFull(s))
    {
        return;
    }
    else
    {
        s->data[++s->top] = data;
    }
}

void pop(node *s, int *data)
{
    if (isempty(s))
    {
        return;
    }
    else
    {
        *data = s->data[s->top--];
    }
}

// now its queue

#define MAX 5

typedef struct
{
    int data[MAX];
    int front, rear;
} Queue;

void init(Queue *q)
{
    q->front = 0;
    q->rear = -1;
}

bool isEmpty(Queue *q)
{
    return q->rear < q->front;
}

bool isFull(Queue *q)
{
    return q->rear == MAX - 1;
}

void enqueue(Queue *q, int val)
{
    if (isFull(q))
    {
        printf("Queue Overflow\n");
        return;
    }
    q->data[++q->rear] = val;
}

int dequeue(Queue *q)
{
    if (isEmpty(q))
    {
        printf("Queue Underflow\n");
        return -1;
    }
    return q->data[q->front++];
}
