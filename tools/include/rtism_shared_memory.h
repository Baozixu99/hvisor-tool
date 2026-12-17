#ifndef RTISM_SHARED_MEMORY_H
#define RTISM_SHARED_MEMORY_H

#include <stddef.h>
#include <stdint.h>

#define RTISM_NUM_PRIORITIES        8
#define RTISM_TOTAL_SIZE            0x10000
#define RTISM_QUEUE_SIZE            (RTISM_TOTAL_SIZE / RTISM_NUM_PRIORITIES)
#define RTISM_SHM_BASE_PADDR        0xDE400000UL
#define RTISM_GET_QUEUE_PADDR(prio) (RTISM_SHM_BASE_PADDR + ((prio) * RTISM_QUEUE_SIZE))
#define RTISM_PRIO_HIGH_CRIT_START  0
#define RTISM_PRIO_LOW_CRIT_START   4
#define RTISM_INITIALIZED           0xEEEEEEEEU

/* Shared with the other endpoint. wait_h is the producer index and
 * proc_ing_h is the consumer index. The entries follow the queue header. */
typedef struct {
    uint16_t deal_state : 1;
    uint16_t service_result : 2;
} RtismMsgFlag;

typedef struct {
    RtismMsgFlag flag;
    uint16_t service_id;
    uint32_t offset;
    uint32_t length;
} __attribute__((aligned(4))) RtismMsg;

typedef struct {
    RtismMsg msg;
    uint16_t cur_idx;
    uint16_t nxt_idx;
} __attribute__((aligned(4))) RtismMsgEntry;

typedef struct {
    volatile uint32_t working_mark;
    uint16_t buf_size;
    volatile uint16_t empty_h;
    volatile uint16_t wait_h;
    volatile uint16_t proc_ing_h;
    RtismMsgEntry entries[];
} __attribute__((aligned(4))) RtismMsgQueue;

_Static_assert(sizeof(RtismMsg) == 12, "RTISM message size");
_Static_assert(sizeof(RtismMsgEntry) == 16, "RTISM entry size");
_Static_assert(offsetof(RtismMsgQueue, entries) == 12, "RTISM queue header size");
_Static_assert(offsetof(RtismMsgQueue, wait_h) == 8, "RTISM producer index");

#endif
