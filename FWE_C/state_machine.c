#include <stdbool.h>
#include <stdint.h>

typedef enum
{
    ST_IDLE = 0,
    ST_SCANNING,
    ST_AUTH,
    ST_ASSOC,
    ST_CONNECTED,
} wifi_state_t;

typedef enum
{
    EV_SCAN_DONE = 0,
    EV_AUTH_OK,
    EV_ASSOC_OK,
    EV_TIMEOUT,
    EV_DISCONNECT,
} wifi_event_t;

typedef struct
{
    wifi_state_t st;
    uint32_t invalid_transitions;
} wifi_sm_t;

void wifi_sm_handle(wifi_sm_t *sm, wifi_event_t ev)
{
    if (!sm)
        return;

    if (ev == EV_DISCONNECT)
    {
        sm->st = ST_IDLE;
        return;
    }

    if (ev == EV_TIMEOUT)
    {
        if (sm->st != ST_CONNECTED)
        {
            sm->st = ST_SCANNING;
        }
        return;
    }

    switch (sm->st)
    {
    case ST_IDLE:

        break;

    case ST_SCANNING:
        if (ev == EV_SCAN_DONE)
            sm->st = ST_AUTH;
        else
            sm->invalid_transitions++;
        break;

    case ST_AUTH:
        if (ev == EV_AUTH_OK)
            sm->st = ST_ASSOC;
        else
            sm->invalid_transitions++;
        break;

    case ST_ASSOC:
        if (ev == EV_ASSOC_OK)
            sm->st = ST_CONNECTED;
        else
            sm->invalid_transitions++;

    case ST_CONNECTED:

        break;

    default:
        sm->invalid_transitions;
        sm->st == ST_IDLE;
        break;
    }
}