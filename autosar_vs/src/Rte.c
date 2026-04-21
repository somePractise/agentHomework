#include "Rte.h"
#include "Det.h"

#include <stdatomic.h>
#include <string.h>
#include <stdint.h>

/* Local Det identifiers */
#define RTE_MODULE_ID 90u
#define RTE_WRITE_API_ID 1u
#define RTE_READ_API_ID  2u

#define RTE_E_PARAM_POINTER 0x01u
#define RTE_E_SIZE          0x02u
#define RTE_E_PORT          0x03u

/* Seqlock-based shadow buffer implementation.
 * Writers increment sequence to odd while writing and make it even when done.
 * Readers retry if they observe odd/changed sequence.
 */

typedef atomic_uint Rte_SeqType;

typedef struct {
    Rte_SeqType seq;
    uint8_t buf[2][RTE_MAX_DATA_SIZE];
    size_t size; /* last written size */
} Rte_SlotType;

static Rte_SlotType rte_slots[RTE_MAX_PORTS];

void Rte_Init(void)
{
    for (size_t i = 0; i < RTE_MAX_PORTS; ++i) {
        atomic_init(&rte_slots[i].seq, 0u);
        rte_slots[i].size = 0u;
        /* No need to init buffers */
    }
}

Rte_StatusType Rte_Write(Rte_PortIdType portId, const void *data, size_t size)
{
    if (portId >= RTE_MAX_PORTS) {
        Det_ReportError(RTE_MODULE_ID, 0u, RTE_WRITE_API_ID, RTE_E_PORT);
        return RTE_E_NOT_OK;
    }
    if (size > RTE_MAX_DATA_SIZE) {
        Det_ReportError(RTE_MODULE_ID, 0u, RTE_WRITE_API_ID, RTE_E_SIZE);
        return RTE_E_NOT_OK;
    }

    Rte_SlotType *slot = &rte_slots[portId];

    unsigned int seq = atomic_load_explicit(&slot->seq, memory_order_relaxed);
    /* make seq odd to indicate in-progress (seq+1 is odd if seq is even) */
    unsigned int inprog = seq + 1u;
    atomic_store_explicit(&slot->seq, inprog, memory_order_release);

    /* write into buffer selected by inprog bit */
    unsigned int idx = inprog & 1u;
    memcpy(slot->buf[idx], data, size);
    slot->size = size;

    /* complete write by incrementing seq to even */
    atomic_store_explicit(&slot->seq, inprog + 1u, memory_order_release);

    return RTE_E_OK;
}

Rte_StatusType Rte_Read(Rte_PortIdType portId, void *data, size_t size)
{
    if (portId >= RTE_MAX_PORTS) {
        Det_ReportError(RTE_MODULE_ID, 0u, RTE_READ_API_ID, RTE_E_PORT);
        return RTE_E_NOT_OK;
    }
    if (size > RTE_MAX_DATA_SIZE) {
        Det_ReportError(RTE_MODULE_ID, 0u, RTE_READ_API_ID, RTE_E_SIZE);
        return RTE_E_NOT_OK;
    }

    Rte_SlotType *slot = &rte_slots[portId];

    for (;;) {
        unsigned int seq1 = atomic_load_explicit(&slot->seq, memory_order_acquire);
        if (seq1 & 1u) {
            /* writer in progress, retry */
            continue;
        }
        unsigned int idx = seq1 & 1u;
        size_t copy_size = (size <= slot->size) ? size : slot->size;
        memcpy(data, slot->buf[idx], copy_size);
        unsigned int seq2 = atomic_load_explicit(&slot->seq, memory_order_acquire);
        if (seq1 == seq2) {
            /* successful stable read */
            /* if requested size > last written size, zero remaining */
            if (size > copy_size) {
                uint8_t *p = (uint8_t *)data;
                memset(p + copy_size, 0, size - copy_size);
            }
            return RTE_E_OK;
        }
        /* otherwise retry */
    }

    /* unreachable */
    return RTE_E_NOT_OK;
}
