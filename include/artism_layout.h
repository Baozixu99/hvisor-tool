#ifndef HVISOR_ARTISM_LAYOUT_H
#define HVISOR_ARTISM_LAYOUT_H

/* The driver and ARTISM client must identify the same complete RAM mapping. */
#define ARTISM_SHM_BASE_PADDR 0xDE400000UL
#define ARTISM_TOTAL_SIZE     0x00100000UL

#endif
