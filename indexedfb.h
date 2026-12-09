// Generic indexed 256 color framebuffer with scrolling.

// todo: Consider supporting the other SDL indexed pixel formats

#ifndef VHW_IFB_H_
#define VHW_IFB_H_

#include <stdint.h>

struct SDL_Surface;

// Allocates the internal VRAM, display surface, and palette
void ifb_init(uint32_t vram_size);

// Overwrites all palette colors with the defaults
void ifb_reset_colors();
// Change display dimensions
void ifb_set_display_resolution(uint16_t w, uint16_t h);
// Full scrollable region, rendering wraps past these bounds
void ifb_set_framebuffer_size(uint16_t w, uint16_t h);
// Offset into VRAM where the framebuffer starts
void ifb_set_framebuffer_addr(uint32_t addr);
// Display rendering starts at this position in the framebuffer
void ifb_set_scroll(uint16_t x, uint16_t y);
void ifb_set_scroll_x(uint16_t x);
void ifb_set_scroll_y(uint16_t y);
// Associates a palette index with an RGB color
void ifb_set_color(uint8_t col_idx, uint8_t r, uint8_t g, uint8_t b);

// Wrapped VRAM access
void ifb_vram_write(uint32_t addr, uint8_t val);
uint8_t ifb_vram_read(uint32_t addr);

// Calculates the VRAM address of a pixel in framebuffer space
uint32_t ifb_pixel_addr(uint16_t x, uint16_t y);

// Access a pixel in framebuffer space
uint8_t ifb_read_pixel(uint16_t x, uint16_t y);
void ifb_write_pixel(uint16_t x, uint16_t y, uint8_t col_idx);

// Read current values
uint16_t ifb_display_w();
uint16_t ifb_display_h();
uint16_t ifb_framebuffer_w();
uint16_t ifb_framebuffer_h();
uint32_t ifb_framebuffer_addr();
uint16_t ifb_scroll_x();
uint16_t ifb_scroll_y();
uint8_t ifb_color_r(uint8_t col_idx);
uint8_t ifb_color_g(uint8_t col_idx);
uint8_t ifb_color_b(uint8_t col_idx);

// Renders the current state to the internal display surface and returns it.
// The pointer may be invalidated by any of the other functions.
struct SDL_Surface *ifb_render();

// Frees the resources alocated by ifb_init()
void ifb_free();

#endif