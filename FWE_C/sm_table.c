#include "header.h"

typedef enum
{
    DISCONNECTED = 0,
    SCANNING,
    ASSOCIATING,
    CONNECTED,
    ST_MAX
} state_t;

typedef enum
{
    SCAN_START = 0,
    SCAN_DONE,
    ASSOC_SUCC,
    ASSOC_FAIL,
    DISCONNECT,
    EVT_MAX
} event_t;

typedef struct
{
    state_t next_state;
    wifi_action_func action;
    bool valid;
} transition_t;

typedef struct
{
    state_t st;
    uint8_t scan_triggered;
    uint8_t assoc_triggered;
    bool connected;
    uint8_t disconnect_reason;
} wifi_sm_t;

static void on_enter_disconnected(wifi_sm_t *sm)
{
    if (!sm)
        return;
    sm->connected = false;
    sm->scan_triggered = 0u;
    sm->disconnect_reason = 1u;
}

static void on_enter_scanning(wifi_sm_t *sm)
{
    if (!sm)
        return;
    sm->scan_triggered = 1u;
}

static void on_enter_associating(wifi_sm_t *sm)
{
    if (!sm)
        return;
    sm->assoc_triggered = 1u;
}

static void on_enter_connected(wifi_sm_t *sm)
{
    if (!sm)
        return;
    sm->connected = true;
    sm->disconnect_reason = 0u;
}

static const transition_t g_wifi_sm[ST_MAX][EVT_MAX] = {
    [DISCONNECTED] = {
        [SCAN_START] = {SCANNING, on_enter_scanning, true},
    },
    [SCANNING] = {
        [SCAN_DONE] = {ASSOCIATING, on_enter_associating, true},
    },
    [ASSOCIATING] = {
        [ASSOC_SUCC] = {CONNECTED, on_enter_connected, true},
        [ASSOC_FAIL] = {DISCONNECTED, on_enter_disconnected, true},
    },
    [CONNECTED] = {
        [DISCONNECT] = {DISCONNECTED, on_enter_disconnected, true},
    },
};

void wifi_sm_init(wifi_sm_t *sm)
{
    if (!sm)
        return;
    sm->st = DISCONNECTED; // ← initialize state
    sm->scan_triggered = 0u;
    sm->assoc_triggered = 0u;
    sm->connected = false;
    sm->disconnect_reason = 0u;
}

state_t wifi_sm_process_event(wifi_sm_t *sm, event_t ev)
{
    if (!sm || sm->st >= ST_MAX || ev >= EVT_MAX)
        return sm ? sm->st : DISCONNECTED;

    const transition_t *t = &g_wifi_sm[sm->st][ev];

    if (!t->valid)
        return sm->st;

    sm->st = t->next_state;

    if (t->action)
        t->action(sm); // ← was missing entirely

    return sm->st;
}