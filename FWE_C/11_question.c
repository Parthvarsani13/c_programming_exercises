// Here are all 11 problems clean — no solutions, no hints.

// ---

// # Problem 1 — Struct Layout + Pointer Arithmetic

// ```c
// #include <stdio.h>

// typedef struct {
//     char  a;
//     int   b;
//     char  c;
//     short d;
// } Packet;

// int main() {
//     Packet pkt = {'X', 0xDEADBEEF, 'Y', 0x1234};

//     // Q1: What is sizeof(Packet)? Explain why.

//     // Q2: Write a function that takes a void* pointer to any struct
//     //     and prints its raw bytes in hex, given a size.
//     //     Call it on &pkt.

//     // Q3: Without using pkt.b directly, use pointer arithmetic
//     //     starting from (char*)&pkt to read and print the value of b.

//     return 0;
// }
// ```

// ---

// # Problem 2 — Bug Hunt: Linked List

// Find and fix all bugs:

// ```c
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>

// #define MAX_NODES 10

// typedef struct Node {
//     int   id;
//     char *name;
//     struct Node *next;
// } Node;

// Node *create_node(int id, char *name)
// {
//     Node *n = malloc(sizeof(Node));
//     n->id   = id;
//     n->name = name;
//     n->next = NULL;
//     return n;
// }

// void append(Node *head, int id, char *name)
// {
//     Node *new_node = create_node(id, name);
//     Node *curr = head;
//     while (curr->next != NULL)
//         curr = curr->next;
//     curr->next = new_node;
// }

// char *get_name(Node *head, int id)
// {
//     Node *curr = head;
//     while (curr != NULL) {
//         if (curr->id = id)
//             return curr->name;
//         curr = curr->next;
//     }
//     return NULL;
// }

// void free_list(Node *head)
// {
//     while (head != NULL) {
//         free(head);
//         head = head->next;
//     }
// }

// int main()
// {
//     Node *head = create_node(1, "wlan0");
//     append(head, 2, "wlan1");
//     append(head, 3, "wlan2");

//     printf("Node 2 name: %s\n", get_name(head, 2));
//     free_list(head);
//     return 0;
// }
// ```

// ---

// # Problem 3 — Ring Buffer

// ```c
// /*
// ** Implement a fixed-size circular (ring) buffer in C.
// **
// ** Requirements:
// ** - No malloc inside rb_write or rb_read
// ** - External storage passed in at init
// ** - Must distinguish full vs empty correctly
// ** - rb_write and rb_read must be O(1)
// ** - Power-of-2 capacity enforced
// ** - Handle NULL pointers and edge cases
// */

// typedef struct {
//     // your fields
// } RingBuffer;

// int  rb_init(RingBuffer *rb, uint8_t *storage, size_t capacity);
// int  rb_write(RingBuffer *rb, uint8_t data);
// int  rb_read(RingBuffer *rb, uint8_t *out);
// ```

// ---

// # Problem 4 — Bug Hunt: Wi-Fi Frame Parser

// Find and fix all bugs:

// ```c
// #include <stdio.h>
// #include <stdint.h>
// #include <string.h>

// #define HDR_MAGIC   0xDEAD
// #define MAX_PAYLOAD 256

// typedef struct {
//     uint16_t magic;
//     uint16_t length;
//     uint8_t  payload[MAX_PAYLOAD];
//     uint16_t checksum;
// } wifi_frame_t;

// uint16_t compute_checksum(uint8_t *data, uint16_t len)
// {
//     uint16_t sum = 0;
//     for (int i = 0; i < len; i++)
//         sum += data[i];
//     return ~sum;
// }

// int parse_frame(uint8_t *raw, size_t raw_len, wifi_frame_t *out)
// {
//     if (raw_len < sizeof(wifi_frame_t))
//         return -1;

//     memcpy(out, raw, sizeof(wifi_frame_t));

//     if (out->magic != HDR_MAGIC)
//         return -1;

//     if (out->length > MAX_PAYLOAD)
//         out->length = MAX_PAYLOAD;

//     uint16_t expected = compute_checksum(out->payload, out->length);
//     if (expected != out->checksum)
//         return -1;

//     return 0;
// }

// void process_frames(uint8_t *buf, size_t buf_len)
// {
//     wifi_frame_t frame;
//     size_t offset = 0;

//     while (offset < buf_len) {
//         int ret = parse_frame(buf + offset, buf_len - offset, &frame);
//         if (ret == 0)
//             printf("Got frame, payload len: %d\n", frame.length);

//         offset += sizeof(wifi_frame_t);
//     }
// }

// int main()
// {
//     uint8_t raw[512];
//     memset(raw, 0, sizeof(raw));

//     *(uint16_t *)&raw[0] = HDR_MAGIC;
//     *(uint16_t *)&raw[2] = 10;
//     memset(&raw[4], 0xAB, 10);

//     process_frames(raw, sizeof(raw));
//     return 0;
// }
// ```

// ---

// # Problem 5 — Packet Reorder

// ```c
// /*
// ** Implement:
// **
// **     int packet_reorder(uint8_t **pkts, uint16_t *seqnums, int count);
// **
// ** Wi-Fi 802.11 frames arrive out of order.
// ** Sort pkts[] by seqnums[] ascending, in-place.
// ** seqnums[] must stay in sync with pkts[] after sorting.
// **
// ** Constraints:
// ** - No malloc
// ** - Handle 12-bit sequence number wraparound (0–4095)
// ** - count <= 64
// ** - Return 0 on success, -1 on invalid input
// */
// ```

// ---

// # Problem 6 — Implement memcpy

// ```c
// /*
// ** Implement your own memcpy.
// **
// ** Constraints:
// ** - Handle overlapping src and dst correctly
// ** - Word-align your copy for performance (copy 4 bytes at a time where possible)
// ** - Return dst
// ** - No standard library calls
// */

// void *my_memcpy(void *dst, const void *src, size_t n);
// ```

// ---

// # Problem 7 — Bit Manipulation

// ```c
// /*
// ** Implement these 6 functions for a Wi-Fi chip register access layer.
// ** All registers are 32-bit.
// ** No standard library. No conditionals where specified.
// */

// // 1. Set bit at position pos (0=LSB)
// uint32_t bit_set(uint32_t reg, uint8_t pos);

// // 2. Clear bit at position pos
// uint32_t bit_clear(uint32_t reg, uint8_t pos);

// // 3. Toggle bit at position pos
// uint32_t bit_toggle(uint32_t reg, uint8_t pos);

// // 4. Check if bit at pos is set — return 1 or 0, NO conditionals
// uint32_t bit_check(uint32_t reg, uint8_t pos);

// // 5. Extract a bitfield: bits [msb:lsb] inclusive
// //    e.g. bit_extract(0xABCD1234, 15, 8) → 0x12
// uint32_t bit_extract(uint32_t reg, uint8_t msb, uint8_t lsb);

// // 6. Count number of set bits — NO conditionals, NO loops
// uint32_t bit_popcount(uint32_t reg);
// ```

// ---

// # Problem 8 — State Machine

// ```c
// /*
// ** Implement a Wi-Fi connection state machine in C.
// **
// ** States:
// **     DISCONNECTED → SCANNING → ASSOCIATING → CONNECTED → DISCONNECTED
// **
// ** Events:
// **     EVT_SCAN_START    (only valid in DISCONNECTED)
// **     EVT_SCAN_DONE     (only valid in SCANNING)
// **     EVT_ASSOC_SUCCESS (only valid in ASSOCIATING)
// **     EVT_ASSOC_FAIL    (only valid in ASSOCIATING)
// **     EVT_DISCONNECT    (only valid in CONNECTED)
// **
// ** Requirements:
// ** - Invalid event in wrong state handled gracefully
// ** - Each transition calls an entry action function
// ** - Table-driven design — no giant switch/case
// ** - Return current state after processing event
// */
// ```

// ---

// # Problem 9 — Endianness

// ```c
// /*
// ** Wi-Fi management frame header received over the air.
// ** Wire format: little-endian.
// ** Host CPU: big-endian.
// **
// ** Implement:
// */

// // 1. Swap bytes of a 16-bit value — no conditionals, no branches
// uint16_t bswap16(uint16_t val);

// // 2. Swap bytes of a 32-bit value — no conditionals, no branches
// uint32_t bswap32(uint32_t val);

// // 3. Parse this raw frame header from a byte buffer
// //    All fields on wire are little-endian
// typedef struct {
//     uint16_t frame_ctrl;
//     uint16_t duration;
//     uint8_t  addr[6];
//     uint16_t seq_ctrl;
// } wifi_mgmt_hdr_t;

// int parse_mgmt_hdr(const uint8_t *buf, size_t buf_len, wifi_mgmt_hdr_t *out);

// // 4. What is wrong with this — explain, don't fix:
// wifi_mgmt_hdr_t *hdr = (wifi_mgmt_hdr_t *)buf;
// ```

// ---

// # Problem 10 — Callback Registry

// ```c
// /*
// ** Implement a Wi-Fi driver event notification system.
// **
// ** Events:
// **     EVT_CONNECTED
// **     EVT_DISCONNECTED
// **     EVT_SCAN_RESULT
// **     EVT_MAX
// **
// ** Callback signature:
// **     void (*wifi_cb_t)(wifi_event_t event, void *ctx);
// **
// ** Requirements:
// ** - Register up to MAX_CBS callbacks per event
// ** - Unregister a specific callback by function pointer
// ** - Fire all registered callbacks for an event
// ** - Each callback receives a void* ctx set at register time
// ** - No dynamic allocation
// ** - No thread safety required
// **
// ** Implement:
// */

// int  cb_registry_init(cb_registry_t *reg);
// int  cb_register(cb_registry_t *reg, wifi_event_t ev, wifi_cb_t cb, void *ctx);
// int  cb_unregister(cb_registry_t *reg, wifi_event_t ev, wifi_cb_t cb);
// void cb_fire(cb_registry_t *reg, wifi_event_t ev);
// ```

// ---

// # Problem 11 — MMIO Register Access

// ```c
// /*
// ** Wi-Fi chip memory-mapped at base address 0x40010000.
// **
// ** Registers (offset from base):
// **   0x00  CTRL     — control register
// **   0x04  STATUS   — read-only status register
// **   0x08  TX_ADDR  — DMA TX buffer address
// **   0x0C  TX_LEN   — DMA TX length
// **   0x10  INT_MASK — interrupt mask register
// **
// ** Implement:
// **
// ** 1. Define the register block as a C struct with correct types
// **
// ** 2. Write reg_read() and reg_write() for single 32-bit register access
// **
// ** 3. Why must these registers be volatile?
// **    Give a specific compiler optimization example of what breaks without it.
// **
// ** 4. Set TX_ADDR and TX_LEN, then set bit 0 of CTRL to start DMA:
// */

// void start_dma(uint32_t buf_addr, uint32_t len);

// /*
// ** 5. What is wrong with this, and how do you fix it in production firmware?
// */

// while (!(REG_READ(STATUS) & STATUS_READY_BIT));
// ```

// ---

// That's your complete practice set. Every problem targets something real — struct layout, bug hunting, data structures, bit manipulation, state machines, protocol parsing, driver patterns.

// When you can solve all 11 cleanly without hints — you're ready for the mock screen. Go practice.