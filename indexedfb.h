// Generic indexed 256 color framebuffer with scrolling.

#ifndef VHW_IFB_H_
#define VHW_IFB_H_

#include "display.h"

#include <stdint.h>

// Overwrites all palette colors with the defaults
void ifb_reset_colors();
// Full scrollable region, rendering wraps past these bounds
void ifb_set_framebuffer_size(uint16_t w, uint16_t h);
// Offset into VRAM where the framebuffer starts
void ifb_set_framebuffer_addr(uint32_t addr);
// Display rendering starts at this position in the framebuffer
void ifb_set_scroll(uint16_t x, uint16_t y);
void ifb_set_scroll_x(uint16_t x);
void ifb_set_scroll_y(uint16_t y);
// Associates a palette index with an RGB color
void ifb_set_color(uint8_t col_idx, struct color col);

// Calculates the VRAM address of a pixel in framebuffer space
uint32_t ifb_pixel_addr(uint16_t x, uint16_t y);

// Access a pixel in framebuffer space
uint8_t ifb_read(uint16_t x, uint16_t y);
void ifb_write(uint16_t x, uint16_t y, uint8_t col_idx);

// Read current values
uint16_t ifb_framebuffer_w();
uint16_t ifb_framebuffer_h();
uint32_t ifb_framebuffer_addr();
uint16_t ifb_scroll_x();
uint16_t ifb_scroll_y();
struct color ifb_color(uint8_t col_idx);

struct color ifb_pixel(uint16_t x, uint16_t y);

#endif