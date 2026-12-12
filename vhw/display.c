#include "display.h"

#include <stddef.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_surface.h>


static struct SDL_Surface *display = NULL;
static uint16_t resolution_w = 640;
static uint16_t resolution_h = 400;
static struct color bg_color = {0, 0, 0};

static struct color background_pixel(uint16_t _x, uint16_t _y) {
    return bg_color;
}

static vhw_pixel_fn plot_pixel = background_pixel;

void vhw_display_set_pixel_fn(vhw_pixel_fn callback) {
    plot_pixel = callback ? callback : background_pixel;
}

void vhw_display_set_res(uint16_t w, uint16_t h) {
    resolution_w = w;
    resolution_h = h;
}

void vhw_display_set_color(struct color c) {
    bg_color = c;
}

uint16_t vhw_display_w() {
    return resolution_w;
}

uint16_t vhw_display_h() {
    return resolution_h;
}

void vhw_display_free() {
    if (display) {
        SDL_DestroySurface(display);
    }
    display = NULL;
}

static void ensure_display() {
    if (display) {
        if (display->w == resolution_w && display->h == resolution_h) {
            return;
        }
        SDL_DestroySurface(display);
    }
    display = SDL_CreateSurface(resolution_w,
                                resolution_h,
                                SDL_PIXELFORMAT_XRGB8888);
}

struct SDL_Surface *vhw_display_render() {
    ensure_display();
    if (SDL_MUSTLOCK(display)) {
        SDL_LockSurface(display);
    }
    const SDL_PixelFormatDetails *fmt = SDL_GetPixelFormatDetails(display->format);
    uint8_t *pixels = (uint8_t*)display->pixels;
    if (!pixels) {
        goto done;
    }
    for (int y = 0; y < resolution_h; y++) {
        uint32_t *row = (uint32_t*)&pixels[y*display->pitch];
        for (int x = 0; x < resolution_w; x++) {
            struct color c = plot_pixel(x, y);
            row[x] = SDL_MapRGB(fmt, NULL, c.r, c.g, c.b);
        }
    }
done:
    if (SDL_MUSTLOCK(display)) {
        SDL_UnlockSurface(display);
    }
    return display;
}
