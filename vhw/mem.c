#include "mem.h"

#include <stdlib.h>
#include <memory.h>

static inline uint32_t mask_for(uint32_t n) {
    if (n <= 1) {
        return 1;
    }
    n--;
    n |= n >> 1;
    n |= n >> 2;
    n |= n >> 4;
    n |= n >> 8;
    n |= n >> 16;  
    return n;
}

struct vhw_memory vhw_mem_alloc(uint32_t size) {
    size = size ? size : 1;
    return (struct vhw_memory) {
        .ptr = calloc(size, 1),
        .size = size,
        .mask = mask_for(size)
    };
}

void vhw_mem_free(struct vhw_memory *mem) {
    if (!mem) {
        return;
    }
    if (mem->ptr) {
        free(mem->ptr);
    }
    *mem = vhw_NULL;
}

uint8_t vhw_mem_read(struct vhw_memory mem, uint32_t addr) {
    if (!mem.ptr) {
        return 0;
    }
    addr &= mem.mask;
    return addr < mem.size ? ((uint8_t*)mem.ptr)[addr] : 0;
}

uint16_t vhw_mem_read16(struct vhw_memory mem, uint32_t addr) {
    if (!mem.ptr) {
        return 0;
    }
    addr &= mem.mask;
    if (addr >= mem.size - 1) {
        return 0;
    }
    return *(uint16_t*)(mem.ptr + addr);
}

uint32_t vhw_mem_read32(struct vhw_memory mem, uint32_t addr) {
    if (!mem.ptr) {
        return 0;
    }
    addr &= mem.mask;
    if (addr >= mem.size - 3) {
        return 0;
    }
    return *(uint32_t*)(mem.ptr + addr);
}

uint64_t vhw_mem_read64(struct vhw_memory mem, uint32_t addr) {
    if (!mem.ptr) {
        return 0;
    }
    addr &= mem.mask;
    if (addr >= mem.size - 7) {
        return 0;
    }
    return *(uint64_t*)(mem.ptr + addr);
}

void vhw_mem_write(struct vhw_memory mem, uint32_t addr, uint8_t val) {
    if (!mem.ptr) {
        return;
    }
    addr &= mem.mask;
    if (addr >= mem.size) {
        return;
     }
     ((uint8_t*)mem.ptr)[addr] = val;
}

void vhw_mem_write16(struct vhw_memory mem, uint32_t addr, uint16_t val) {
    if (!mem.ptr) {
        return;
    }
    addr &= mem.mask;
    if (addr >= mem.size) {
        return;
     }
     *(uint16_t*)(mem.ptr + addr) = val;
}

void vhw_mem_write32(struct vhw_memory mem, uint32_t addr, uint32_t val) {
    if (!mem.ptr) {
        return;
    }
    addr &= mem.mask;
    if (addr >= mem.size) {
        return;
     }
     *(uint32_t*)(mem.ptr + addr) = val;
}

void vhw_mem_write64(struct vhw_memory mem, uint32_t addr, uint64_t val) {
    if (!mem.ptr) {
        return;
    }
    addr &= mem.mask;
    if (addr >= mem.size) {
        return;
     }
     *(uint64_t*)(mem.ptr + addr) = val;
}
