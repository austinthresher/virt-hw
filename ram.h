#ifndef VHW_RAM_H_
#define VHW_RAM_H_

#include <stdint.h>
#include <stdbool.h>

void ram_init(uint32_t size);
void vram_init(uint32_t size);
void vram_init_mapped(uint32_t addr, uint32_t size);
void ram_free();

bool vram_mapped();

uint8_t ram_read(uint32_t addr);
uint16_t ram_read16(uint32_t addr);
uint32_t ram_read32(uint32_t addr);
uint64_t ram_read64(uint32_t addr);

void ram_write(uint32_t addr, uint8_t val);
void ram_write16(uint32_t addr, uint16_t val);
void ram_write32(uint32_t addr, uint32_t val);
void ram_write64(uint32_t addr, uint64_t val);

// Note that VRAM functions always address from 0, even when mapped

uint8_t vram_read(uint32_t addr);
uint16_t vram_read16(uint32_t addr);
uint32_t vram_read32(uint32_t addr);
uint64_t vram_read64(uint32_t addr);

void vram_write(uint32_t addr, uint8_t val);
void vram_write16(uint32_t addr, uint16_t val);
void vram_write32(uint32_t addr, uint32_t val);
void vram_write64(uint32_t addr, uint64_t val);

#endif