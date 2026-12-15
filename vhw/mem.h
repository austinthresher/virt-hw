#ifndef VHW_MEM_H_
#define VHW_MEM_H_

#include <stdint.h>

// This should be small enough to pass either by value or reference as needed.
// todo: benchmark versions of mem_read/mem_write by val/ref to decide for sure

// While vhw_mem_alloc and vhw_mem_free are provided, their use isn't
// required. This can just as easily point at static memory, a subregion of
// another, etc.
struct vhw_memory {
    void *ptr;
    uint32_t size;
    uint32_t mask;
};

#define vhw_NULL ((struct vhw_memory){0, 0, 0})

// The mask is calculated as the smallest mask that contains size bytes
struct vhw_memory vhw_mem_alloc(uint32_t size);

// Be careful to only call this on memory allocated by vhw_memory_alloc
void vhw_mem_free(struct vhw_memory *mem);

// The mask determines what bits participate in addressing. Bounds are checked
// after masking, and any OOB reads return 0. OOB writes are ignored.

uint8_t vhw_mem_read(struct vhw_memory mem, uint32_t addr);
void vhw_mem_write(struct vhw_memory mem, uint32_t addr, uint8_t val);

// Note that when an address to these functions is partially OOB, they behave
// as if the entire address was OOB.
uint16_t vhw_mem_read16(struct vhw_memory mem, uint32_t addr);
uint32_t vhw_mem_read32(struct vhw_memory mem, uint32_t addr);
uint64_t vhw_mem_read64(struct vhw_memory mem, uint32_t addr);
void vhw_mem_write16(struct vhw_memory mem, uint32_t addr, uint16_t val);
void vhw_mem_write32(struct vhw_memory mem, uint32_t addr, uint32_t val);
void vhw_mem_write64(struct vhw_memory mem, uint32_t addr, uint64_t val);



#endif