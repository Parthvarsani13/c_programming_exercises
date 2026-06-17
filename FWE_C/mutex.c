#include <stdint.h>

/*
 * Simplified PI mutex — real RTOS implementations embed this
 * directly in the TCB (Task Control Block) and scheduler.
 * This sketch shows the essential fields and logic.
 */

typedef struct
{
    uint8_t locked;        /* 0 = free, 1 = held              */
    uint8_t original_prio; /* holder's real priority          */
    uint8_t boosted_prio;  /* current (possibly boosted) prio */
    void *holder_tcb;      /* pointer to holder's TCB         */
    void *wait_list;       /* list of blocked tasks           */
} PIMutex;

/*
 * pi_mutex_lock — acquire mutex, boost holder if needed.
 *
 * tcb  : calling task's TCB pointer
 * prio : calling task's current priority (lower = higher prio
 *         in typical RTOS convention — FreeRTOS uses higher = higher)
 */
int pi_mutex_lock(PIMutex *m, void *tcb, uint8_t prio)
{

    if (!m->locked)
    {
        /* mutex is free — acquire it */
        m->locked = 1;
        m->holder_tcb = tcb;
        m->original_prio = get_task_prio(tcb);
        m->boosted_prio = m->original_prio;
        return 1; /* acquired */
    }

    /*
     * Mutex is held. Check if we need to boost the holder.
     * Convention: higher numeric value = higher priority.
     */
    if (prio > m->boosted_prio)
    {
        m->boosted_prio = prio;
        set_task_prio(m->holder_tcb, prio); /* boost holder NOW */
    }

    /* Add calling task to wait list and block it */
    wait_list_add(m->wait_list, tcb);
    block_task(tcb);
    return 0; /* blocked — will be woken on unlock */
}

void pi_mutex_unlock(PIMutex *m)
{

    /* Restore holder's priority to its original value */
    set_task_prio(m->holder_tcb,
                  m->original_prio); /* ← critical restore */
    m->boosted_prio = m->original_prio;

    m->locked = 0;
    m->holder_tcb = NULL;

    /* Wake highest-priority waiter */
    void *next = wait_list_pop_highest(m->wait_list);
    if (next)
        wake_task(next);
}