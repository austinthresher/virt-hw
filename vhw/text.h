#ifndef VHW_TEXT_H_
#define VHW_TEXT_H_

#include "types.h"
#include "mem.h"

#include <stdint.h>
#include <stdbool.h>

typedef uint16_t (*vhw_font_fn)(uint8_t ch, uint8_t row);

void vhw_text_memory(struct vhw_memory vram);
void vhw_text_set_columns(uint8_t cols);

// Interleaved true means each character is 2 bytes apart, like CGA text mode.
// Interleaved false means a dense layout with each character 1 byte apart.
void vhw_text_set_char_addr(uint32_t addr, bool interleaved);
// Interleaved behaves the same here. The attr table is ignored in monochrome.
// For interleaved to work properly, set the attr address to char addr + 1
void vhw_text_set_attr_addr(uint32_t addr, bool interleaved);

uint32_t vhw_text_addr_of_char(uint8_t x, uint8_t y);
uint32_t vhw_text_addr_of_attr(uint8_t x, uint8_t y);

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
void vhw_text_set_monochrome(uint8_t fg, uint8_t bg);
// Color mode uses the attr table to assign indices of 0-15 to the BG and FG of
// each character cell. The most-significant 4 bits are the BG color, least
// significant are the FG. The offsets are added to the resulting index,
// allowing a total of 32 distinct colors onscreen and quick palette swapping.
void vhw_text_set_color(uint8_t fg_offset, uint8_t bg_offset);
// Fonts can be up to 16 pixels wide. They're shifted out MSB to LSB.
void vhw_text_set_char_size(uint8_t width, uint8_t height);
// Pass NULL to use the default font (8x8 CP437)
void vhw_text_set_font(vhw_font_fn font_fn);
// Set this as the font function to load character pixels from vram. The
// expected memory layout depends on vhw_set_char_size. If the character
// width is 8 or smaller, it assumes each row of pixels is stored in a byte.
// Otherwise, it expects two bytes per pixel row. It expects each character
// to have as many rows as the character height.
uint16_t vhw_text_vram_font(uint8_t ch, uint8_t row);
// The base address vhw_text_vram_font reads from
void vhw_text_vram_font_set_addr(uint32_t addr);

struct vhw_display_mode vhw_text_mode();

#endif