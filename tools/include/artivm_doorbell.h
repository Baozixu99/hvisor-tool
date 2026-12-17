#ifndef ARTIVM_DOORBELL_H
#define ARTIVM_DOORBELL_H

#include <stdint.h>
#include "artivm_layout.h"

/* Only the first word is implemented. Zero warms up the mapping.
 * Nonzero writes encode the zone in bits 31:16 and service in bits 15:0. */
struct ArtivmCtrl {
    volatile uint32_t ipi_trigger;
    uint32_t reserved[15];
};

#define ARTIVM_CTRL_SIZE sizeof(struct ArtivmCtrl)
_Static_assert(ARTIVM_CTRL_SIZE == 64, "ARTIVM doorbell layout");

#endif
