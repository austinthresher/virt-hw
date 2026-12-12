#include "ram.h"

#include <memory.h>
#include <stdlib.h>


static uint8_t *ram = NULL;
static uint8_t *vram = NULL;
static uint32_t ram_size = 0;
static uint32_t vram_size = 0;
static uint32_t vram_base = 0;

void vhw_ram_init(uint32_t size) {
    ram_size = size ? size : 1;
    bool mapped = vhw_vram_mapped();
    ram = realloc(ram, ram_size);
    if (mapped) {
        vhw_vram_init_mapped(vram_base, vram_size);
    }
}

void vhw_vram_init(uint32_t size) {
    vram_size = size ? size : 1;
    if (vhw_vram_mapped()) {
        vram_base = 0;
        vram = malloc(vram_size);
    } else {
        vram = realloc(vram, vram_size);
    }
}

void vhw_vram_init_mapped(uint32_t addr, uint32_t size) {
    if (!vhw_vram_mapped()) {
        free(vram);
        vram = NULL;
    }
    vram_size = size;
    vram_base = addr;

    // Guarantee enough memory to avoid OOB.
    // Should probably log a warning or something.
    if (ram_size < vram_base + vram_size) {
        vhw_ram_init(vram_base + vram_size);
    }

    vram = &ram[vram_base];
}

void vhw_ram_free() {
    if (!vhw_vram_mapped()) {
        free(vram);
    }
    vram = NULL;
    vram_base = 0;
    vram_size = 0;
    if (ram) {
        free(ram);
    }
    ram = NULL;
    ram_size = 0;
}

bool vhw_vram_mapped() {
    return vram_base || vram == ram;
}

uint8_t vhw_ram_read(uint32_t addr) {
    if (!ram) {
        return 0;
    }
    return ram[addr % ram_size];
}

uint16_t vhw_ram_read16(uint32_t addr) {
    if (!ram) {
        return 0;
    }
    addr = addr % ram_size;
    if (addr < ram_size-1) {
        return ((uint16_t*)ram)[addr];
    }
    return ram[ram_size-1] | (ram[0] << 8);
}

uint32_t vhw_ram_read32(uint32_t addr) {
    if (!ram) {
        return 0;
    }
    addr = addr % ram_size;
    if (addr < ram_size-3) {
        return ((uint32_t*)ram)[addr];
    }
    uint32_t v = ram[addr];
    v |= (uint32_t)ram[addr = (addr + 1) % ram_size] << 8;
    v |= (uint32_t)ram[addr = (addr + 1) % ram_size] << 16;
    return v | ((uint32_t)ram[(addr + 1) % ram_size] << 24);
}

uint64_t vhw_ram_read64(uint32_t addr) {
    if (!ram) {
        return 0;
    }
    addr = addr % ram_size;
    if (addr < ram_size-7) {
        return ((uint64_t*)ram)[addr];
    }
    uint64_t v = ram[addr];
    v |= (uint64_t)ram[addr = (addr + 1) % ram_size] << 8;
    v |= (uint64_t)ram[addr = (addr + 1) % ram_size] << 16;
    v |= (uint64_t)ram[addr = (addr + 1) % ram_size] << 24;
    v |= (uint64_t)ram[addr = (addr + 1) % ram_size] << 32;
    v |= (uint64_t)ram[addr = (addr + 1) % ram_size] << 40;
    v |= (uint64_t)ram[addr = (addr + 1) % ram_size] << 48;
    return v | ((uint64_t)ram[(addr + 1) % ram_size] << 56);
}

void vhw_ram_write(uint32_t addr, uint8_t val) {
    if (!ram) {
        return;
    }
    ram[addr % ram_size] = val;
}

void vhw_ram_write16(uint32_t addr, uint16_t val) {
    if (!ram) {
        return;
    }
    addr = addr % ram_size;
    if (addr < ram_size-1) {
        ((uint16_t*)ram)[addr] = val;
    }
    ram[ram_size-1] = val & 0xFF;
    ram[0] = (val >> 8) & 0xFF;
}

void vhw_ram_write32(uint32_t addr, uint32_t val) {
    if (!ram) {
        return;
    }
    addr = addr % ram_size;
    if (addr < ram_size-3) {
        ((uint32_t*)ram)[addr] = val;
    }
    ram[addr] = val & 0xFF;
    ram[addr = (addr + 1) % ram_size] = (val << 8) & 0xFF;
    ram[addr = (addr + 1) % ram_size] = (val << 16) & 0xFF;
    ram[addr = (addr + 1) % ram_size] = (val << 24) & 0xFF;
}

void vhw_ram_write64(uint32_t addr, uint64_t val) {
    if (!ram) {
        return;
    }
    addr = addr % ram_size;
    if (addr < ram_size-7) {
        ((uint64_t*)ram)[addr] = val;
    }
    ram[addr] = val & 0xFF;
    ram[addr = (addr + 1) % ram_size] = (val << 8) & 0xFF;
    ram[addr = (addr + 1) % ram_size] = (val << 16) & 0xFF;
    ram[addr = (addr + 1) % ram_size] = (val << 24) & 0xFF;
    ram[addr = (addr + 1) % ram_size] = (val << 32) & 0xFF;
    ram[addr = (addr + 1) % ram_size] = (val << 40) & 0xFF;
    ram[addr = (addr + 1) % ram_size] = (val << 48) & 0xFF;
    ram[addr = (addr + 1) % ram_size] = (val << 56) & 0xFF;
}

uint8_t vhw_vram_read(uint32_t addr) {
    if (!vram) {
        return 0;
    }
    return vram[addr % vram_size];
}

uint16_t vhw_vram_read16(uint32_t addr) {
    if (!vram) {
        return 0;
    }
    addr = addr % vram_size;
    if (addr < vram_size-1) {
        return ((uint16_t*)vram)[addr];
    }
    return vram[vram_size-1] | (vram[0] << 8);
}

uint32_t vhw_vram_read32(uint32_t addr) {
    if (!vram) {
        return 0;
    }
    addr = addr % vram_size;
    if (addr < vram_size-3) {
        return ((uint32_t*)vram)[addr];
    }
    uint32_t v = vram[addr];
    v |= (uint32_t)vram[addr = (addr + 1) % vram_size] << 8;
    v |= (uint32_t)vram[addr = (addr + 1) % vram_size] << 16;
    return v | ((uint32_t)vram[(addr + 1) % vram_size] << 24);
}

uint64_t vhw_vram_read64(uint32_t addr) {
    if (!vram) {
        return 0;
    }
    addr = addr % vram_size;
    if (addr < vram_size-7) {
        return ((uint64_t*)vram)[addr];
    }
    uint64_t v = vram[addr];
    v |= (uint64_t)vram[addr = (addr + 1) % vram_size] << 8;
    v |= (uint64_t)vram[addr = (addr + 1) % vram_size] << 16;
    v |= (uint64_t)vram[addr = (addr + 1) % vram_size] << 24;
    v |= (uint64_t)vram[addr = (addr + 1) % vram_size] << 32;
    v |= (uint64_t)vram[addr = (addr + 1) % vram_size] << 40;
    v |= (uint64_t)vram[addr = (addr + 1) % vram_size] << 48;
    return v | ((uint64_t)vram[(addr + 1) % vram_size] << 56);
}

void vhw_vram_write(uint32_t addr, uint8_t val) {
    if (!vram) {
        return;
    }
    vram[addr % vram_size] = val;
}

void vhw_vram_write16(uint32_t addr, uint16_t val) {
    if (!vram) {
        return;
    }
    addr = addr % vram_size;
    if (addr < vram_size-1) {
        ((uint16_t*)vram)[addr] = val;
    }
    vram[vram_size-1] = val & 0xFF;
    vram[0] = (val >> 8) & 0xFF;
}

void vhw_vram_write32(uint32_t addr, uint32_t val) {
    if (!vram) {
        return;
    }
    addr = addr % vram_size;
    if (addr < vram_size-3) {
        ((uint32_t*)vram)[addr] = val;
    }
    vram[addr] = val & 0xFF;
    vram[addr = (addr + 1) % vram_size] = (val << 8) & 0xFF;
    vram[addr = (addr + 1) % vram_size] = (val << 16) & 0xFF;
    vram[addr = (addr + 1) % vram_size] = (val << 24) & 0xFF;
}

void vhw_vram_write64(uint32_t addr, uint64_t val) {
    if (!vram) {
        return;
    }
    addr = addr % vram_size;
    if (addr < vram_size-7) {
        ((uint64_t*)vram)[addr] = val;
    }
    vram[addr] = val & 0xFF;
    vram[addr = (addr + 1) % vram_size] = (val << 8) & 0xFF;
    vram[addr = (addr + 1) % vram_size] = (val << 16) & 0xFF;
    vram[addr = (addr + 1) % vram_size] = (val << 24) & 0xFF;
    vram[addr = (addr + 1) % vram_size] = (val << 32) & 0xFF;
    vram[addr = (addr + 1) % vram_size] = (val << 40) & 0xFF;
    vram[addr = (addr + 1) % vram_size] = (val << 48) & 0xFF;
    vram[addr = (addr + 1) % vram_size] = (val << 56) & 0xFF;
}
