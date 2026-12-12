#ifndef VHW_DISPLAY_H_
#define VHW_DISPLAY_H_

#include "types.h"

#include <stdint.h>

struct SDL_Surface;

typedef struct color (*vhw_pixel_fn)(uint16_t x, uint16_t y);

// This function will get called for each pixel, left to right, top to bottom
void vhw_display_set_pixel_fn(vhw_pixel_fn callback);
// This directly sets the size of the surface returned by vhw_display_render
void vhw_display_set_res(uint16_t w, uint16_t h);
// The default color returned when no external pixel function is set
void vhw_display_set_color(struct color c);

uint16_t vhw_display_w();
uint16_t vhw_display_h();
void vhw_display_free();

// Don't free this surface manually, let display_free() handle it
struct SDL_Surface *vhw_display_render();

#endif