#ifndef VHW_TEXT_H_
#define VHW_TEXT_H_

#include "types.h"
#include "mem.h"

#include <stdint.h>
#include <stdbool.h>

void vhw_text_memory(struct vhw_memory vram);
void vhw_text_set_columns(uint8_t cols);

// Interleaved true means each character is 2 bytes apart, like CGA text mode.
// Interleaved false means a dense layout with each character 1 byte apart.
void vhw_text_set_char_addr(uint32_t addr, bool interleaved);
// Interleaved behaves the same here. The attr table is ignored in monochrome.
// For interleaved to work properly, set the attr address to char addr + 1
void vhw_text_set_attr_addr(uint32_t addr, bool interleaved);

char vhw_text_read_char(uint8_t x, uint8_t y);
uint8_t vhw_text_read_attr(uint8_t x, uint8_t y);
void vhw_text_write_char(uint8_t x, uint8_t y, char c);
void vhw_text_write_attr(uint8_t x, uint8_t y, uint8_t attr);
void vhw_text_write_char_attr(uint8_t x, uint8_t y, char c, uint8_t attr);
void vhw_text_write_string(uint8_t x, uint8_t y, const char *str);
void vhw_text_write_string_attr(uint8_t x, uint8_t y, const char *str, uint8_t attr);
// Enables or disables double-sized pixels on each axis.
void vhw_text_set_double(bool x, bool y);
// Monochrome mode uses a single palette color (0-255) for BG and FG each
void vhw_text_set_monochrome(uint8_t bg, uint8_t fg);
// Color mode uses the attr table to assign palette colors 0-15 to the BG and
// FG of each character cell. The most-significant 4 bits are the BG color,
// least significant are the FG.
void vhw_text_set_color();

struct vhw_display_mode vhw_text_mode();

#endif