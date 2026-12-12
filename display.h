#ifndef VHW_DISPLAY_H_
#define VHW_DISPLAY_H_

#include <stdint.h>

struct SDL_Surface;

struct color {
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

typedef struct color (*vhw_pixel_fn)(uint16_t x, uint16_t y);

// This function will get called for each pixel, left to right, top to bottom
void vhw_display_set_pixel_fn(vhw_pixel_fn callback);
void vhw_display_set_res(uint16_t w, uint16_t h);
uint16_t vhw_display_w();
uint16_t vhw_display_h();
void vhw_display_free();

// Don't free this surface manually, let display_free() handle it
struct SDL_Surface *vhw_display_render();

#endif