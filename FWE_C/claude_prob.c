#include "header.h"

uint16_t frame_control = 0x0108;

typedef struct node
{
    uint8_t protocol_version; // 2 bits
    uint8_t type;             // 2 bits
    uint8_t subtype;          // 4 bits

    bool to_ds;
    bool from_ds;
    bool more_frag;
    bool retry;
    bool pwr_mgmt;
    bool more_data;
    bool prot_frame;
    bool order;
} frame_control_t;

frame_control_t parse_frame_control(const uint8_t hdr[2])
{
    // load 16 bits of data from hdr into local fc variable
    uint16_t fc = ((uint16_t)hdr[0] << 0) | ((uint16_t)hdr[1] << 8);

    // local structure variable to store values from the buf
    frame_control_t fct = {0};

    fct.protocol_version = (uint8_t)(fc & 0x3);
    fct.type    = (uint8_t)((fc >> 2) & 0x3);  // shift first, cast last
    fct.subtype = (uint8_t)((fc >> 4) & 0xF);

    fct.to_ds = ((fc >> 8) & 1u) ? true : false;
    fct.from_ds = ((fc >> 9) & 1u) ? true : false;

    // like this shift the bits and extract the value of interested

    return fct;
}