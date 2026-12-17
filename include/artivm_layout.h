#ifndef HVISOR_ARTIVM_LAYOUT_H
#define HVISOR_ARTIVM_LAYOUT_H

#define ARTIVM_CTRL_PA        0x6e410000UL

/* The driver and ARTIVM client must identify the same complete RAM mapping. */
#define ARTIVM_SHM_BASE_PADDR 0xDE400000UL
#define ARTIVM_TOTAL_SIZE     0x00100000UL

#endif
