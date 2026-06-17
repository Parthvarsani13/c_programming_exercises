#include "header.h"

typedef struct bss_entry
{
    char bssid[18];         // "aa:bb:cc:dd:ee:ff"
    char ssid[33];          // max 32 chars + null
    int8_t rssi;            // signal strength in dBm (negative)
    uint32_t freq;          // frequency in MHz e.g. 5180
    struct bss_entry *next; // pointer to next entry
} bss_entry_t;

// adds to front of list, returns pointer to new entry
// returns NULL on failure

bss_entry_t *bss_list_add(bss_entry_t **head,
                          const char *bssid,
                          const char *ssid,
                          int8_t rssi,
                          uint32_t freq)
{
    if (!bssid || !ssid)
        return NULL;

    bss_entry_t *new_node = (bss_entry_t *)malloc(sizeof(bss_entry_t));
    if (!new_node)
        return NULL;

    // assign value to the node
    memcpy(new_node->bssid, bssid, 18);
    memcpy(new_node->ssid, ssid, 33);

    new_node->freq = freq;
    new_node->rssi = rssi;

    // add entry to head
    // check if head is null

    // insertion at first

    if (!head)
    {
        new_node->next = NULL;
        *head = new_node;
    }
    else
    {
        new_node->next = *head;
        *head = new_node;
    }

    return *head;
}

// returns pointer to matching entry, NULL if not found
bss_entry_t* bss_list_find(bss_entry_t *head, const char *bssid)
{
    if(!head)
        return NULL;

    if(!bssid)
        return NULL;

    bss_entry_t *temp = head;

    while(temp)
    {
        if(!memcmp(bssid, temp->bssid, 18))
            return temp;

        temp = temp->next;
    }

    return NULL;
}

// returns 0 on success, -1 if not found
int bss_list_remove(bss_entry_t **head, const char *bssid)
{
    if(!head || !bssid)
        return -1;

    bss_entry_t *temp = *head;
    bss_entry_t *prev = NULL;

    while(temp)
    {
        prev = temp;
        temp = temp->next;
        if(!memcmp(bssid, prev->bssid, 18))
        {
            
        }

    }

}