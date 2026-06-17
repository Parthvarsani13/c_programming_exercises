#include <stddef.h>
#include <stdbool.h>
    
#define MAX_CBS 8

typedef enum
{
    EVT_CONNECTED = 0,
    EVT_DISCONNECTED,
    EVT_SCAN_RESULT,
    EVT_MAX
} wifi_event_t;

typedef void (*wifi_cb_t)(wifi_event_t event, void *ctx);

typedef struct
{
    wifi_cb_t cb;
    void *ctx;
    bool in_use;
} cb_entry_t;

typedef struct
{
    cb_entry_t slots[EVT_MAX][MAX_CBS];
} cb_registry_t;

int cb_registry_init(cb_registry_t *reg)
{
    size_t ev;
    size_t i;

    if (reg == NULL) {
        return -1;
    }

    for (ev = 0; ev < EVT_MAX; ev++) {
        for (i = 0; i < MAX_CBS; i++) {
            reg->slots[ev][i].cb = NULL;
            reg->slots[ev][i].ctx = NULL;
            reg->slots[ev][i].in_use = false;
        }
    }

    return 0;
}

int cb_register(cb_registry_t *reg, wifi_event_t ev, wifi_cb_t cb, void *ctx)
{
    size_t i;

    if ((reg == NULL) || (cb == NULL) || (ev >= EVT_MAX)) {
        return -1;
    }

    for (i = 0; i < MAX_CBS; i++) {
        if (reg->slots[ev][i].in_use == false) {
            reg->slots[ev][i].cb = cb;
            reg->slots[ev][i].ctx = ctx;
            reg->slots[ev][i].in_use = true;
            return 0;
        }
    }

    return -1;
}

int cb_unregister(cb_registry_t *reg, wifi_event_t ev, wifi_cb_t cb)
{
    size_t i;

    if ((reg == NULL) || (cb == NULL) || (ev >= EVT_MAX)) {
        return -1;
    }

    for (i = 0; i < MAX_CBS; i++) {
        if ((reg->slots[ev][i].in_use == true) &&
            (reg->slots[ev][i].cb == cb)) {
            reg->slots[ev][i].cb = NULL;
            reg->slots[ev][i].ctx = NULL;
            reg->slots[ev][i].in_use = false;
            return 0;
        }
    }

    return -1;
}

void cb_fire(cb_registry_t *reg, wifi_event_t ev)
{
    size_t i;
    wifi_cb_t cb;
    void *ctx;

    if ((reg == NULL) || (ev >= EVT_MAX)) {
        return;
    }

    for (i = 0; i < MAX_CBS; i++) {
        if (reg->slots[ev][i].in_use == true) {
            cb = reg->slots[ev][i].cb;
            ctx = reg->slots[ev][i].ctx;

            if (cb != NULL) {
                cb(ev, ctx);
            }
        }
    }
}