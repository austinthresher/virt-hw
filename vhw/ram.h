#ifndef VHW_RAM_H_
#define VHW_RAM_H_

#include <stdint.h>
#include <stdbool.h>

// TODO: Memory-mapping VRAM shouldn't be vhw's concern. Instead, make a handle
// to a generic block of memory we can hand to the other devices to use as they
// need. An application that wants memory mapping can build it on top.

void vhw_ram_init(uint32_t size);
void vhw_vram_init(uint32_t size);
void vhw_vram_init_mapped(uint32_t addr, uint32_t size);
void vhw_ram_free();

bool vhw_vram_mapped();

uint8_t vhw_ram_read(uint32_t addr);
uint16_t vhw_ram_read16(uint32_t addr);
uint32_t vhw_ram_read32(uint32_t addr);
uint64_t vhw_ram_read64(uint32_t addr);

void vhw_ram_write(uint32_t addr, uint8_t val);
void vhw_ram_write16(uint32_t addr, uint16_t val);
void vhw_ram_write32(uint32_t addr, uint32_t val);
void vhw_ram_write64(uint32_t addr, uint64_t val);

// Note that VRAM functions always address from 0, even when mapped

uint8_t vhw_vram_read(uint32_t addr);
uint16_t vhw_vram_read16(uint32_t addr);
uint32_t vhw_vram_read32(uint32_t addr);
uint64_t vhw_vram_read64(uint32_t addr);

void vhw_vram_write(uint32_t addr, uint8_t val);
void vhw_vram_write16(uint32_t addr, uint16_t val);
void vhw_vram_write32(uint32_t addr, uint32_t val);
void vhw_vram_write64(uint32_t addr, uint64_t val);

#endif