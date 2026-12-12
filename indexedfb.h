// Generic indexed 256 color framebuffer with scrolling.

#ifndef VHW_IFB_H_
#define VHW_IFB_H_

#include "display.h"

#include <stdint.h>

// Writes 
void vhw_ifb_reset_colors();

// Full scrollable region, rendering wraps past these bounds
void vhw_ifb_set_size(uint16_t w, uint16_t h);

// Offset into VRAM where the framebuffer starts
void vhw_ifb_set_addr(uint32_t addr);

// Display rendering starts at this position in the framebuffer
void vhw_ifb_set_scroll(uint16_t x, uint16_t y);
void vhw_ifb_set_scroll_x(uint16_t x);
void vhw_ifb_set_scroll_y(uint16_t y);
void vhw_ifb_scroll_dx(int16_t x);
void vhw_ifb_scroll_dy(int16_t y);

// Associates a palette index with an RGB color
void vhw_ifb_set_color(uint8_t col_idx, struct color col);

// Calculates the VRAM address of a pixel in framebuffer space
uint32_t vhw_ifb_addr_of(uint16_t x, uint16_t y);

// Access a pixel in framebuffer space
uint8_t vhw_ifb_read(uint16_t x, uint16_t y);
void vhw_ifb_write(uint16_t x, uint16_t y, uint8_t col_idx);

// Read current values
uint16_t vhw_ifb_w();
uint16_t vhw_ifb_h();
uint32_t vhw_ifb_addr();
uint16_t vhw_ifb_scroll_x();
uint16_t vhw_ifb_scroll_y();
struct color vhw_ifb_color(uint8_t col_idx);

struct color vhw_ifb_pixel(uint16_t x, uint16_t y);

#endif