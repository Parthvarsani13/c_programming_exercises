#include "header.h"

typedef struct node
{
    int val;
    struct node *next;
} node;

int main()
{
    node *head = create_list(5);

    if (!head)
        return 0;

    head = rev_ll(head);
    nth_node_from_end(head, 3);

    print_list(head);
}

node *rev_ll(node *head)
{
    if (!head)
        return NULL;

    node *cur = head;
    node *prev = NULL;
    node *Next = NULL;

    while (cur)
    {
        Next = cur->next;
        cur->next = prev;
        prev = cur;
        cur = Next;
    }

    return prev;
}

node *middle_of_ll(node *head)
{
    if (!head)
        return NULL;

    node *slow = head;
    node *fast = head;

    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;
}

bool is_cycle(node *head)
{
    if (!head)
        return false;

    if (head->next == NULL)
        return false;

    node *slow = head;
    node *fast = head;

    while (fast->next != NULL && fast != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
            return true;
    }

    return false;
}

void remove_nth_from_end(node **head, int k)
{
    if (!head || !*head || k <= 0)
        return;

    node dummy;
    dummy.next = *head;

    node *fast = &dummy;
    node *slow = &dummy;

    for (int i = 0; i <= k; i++)
    {
        if (!fast)
            return;
        fast = fast->next;
    }

    while (fast)
    {
        fast = fast->next;
        slow = slow->next;
    }

    node *to_delete = slow->next;
    if (!to_delete)
        return;

    slow->next = to_delete->next;
    free(to_delete);

    *head = dummy.next;
}

node *merge_sorted_linkedlist(node *a, node *b)
{
    if (!a)
        return b;
    if (!b)
        return a;

    if (!a && !b)
        return NULL;

    node dummy;
    node *temp = dummy.next;

    node *p = a;
    node *q = b;

    while (p && q)
    {
        if (p->val <= q->val)
        {
            temp->next = p;
            p = p->next;
        }
        else
        {
            temp->next = q;
            q = q->next;
        }

        temp = temp->next;
    }

    if (!p)
        temp->next = q;

    if (!q)
        temp->next = p;

    return dummy.next;
}

node *intersection_pt(node *a, node *b)
{
    if (!a || !b)
        return NULL;

    node *slow = a;
    node *fast = b;

    int ll_len_a = 0;
    int ll_len_b = 0;

    node *m = a;
    node *n = b;

    while (slow)
    {
        slow = slow->next;
        ll_len_a++;
    }

    while (fast)
    {
        fast = fast->next;
        ll_len_b++;
    }

    int diff = ll_len_a - ll_len_b;

    if (diff >= 0)
    {
        for (int i = 0; i < diff; i++)
        {
            m = m->next;
        }

        while (m && n)
        {
            if (m == n)
                return true;

            m = m->next;
            n = n->next;
        }
    }
    else
    {
        for (int i = 0; i < (-diff); i++)
        {
            n = n->next;
        }

        while (m && n)
        {
            if (m == n)
                return true;

            m = m->next;
            n = n->next;
        }
    }
}