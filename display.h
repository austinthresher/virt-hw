#ifndef VHW_DISPLAY_H_
#define VHW_DISPLAY_H_

#include <stdint.h>

struct SDL_Surface;

struct color {
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

typedef struct color (*display_mode_fn)(uint16_t x, uint16_t y);

// This function will get called for each pixel, left to right, top to bottom
void display_set_mode(display_mode_fn callback);
void display_set_resolution(uint16_t w, uint16_t h);
uint16_t display_w();
uint16_t display_h();
void display_free();

// Don't free this surface manually, let display_free() handle it
struct SDL_Surface *display_render();

#endif