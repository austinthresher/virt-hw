#include "display.h"
#include "palette.h"

#include <stddef.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_surface.h>


static struct SDL_Surface *display = NULL;
static uint16_t resolution_w = 640;
static uint16_t resolution_h = 400;

static void null_frame() {}
static void null_line(uint16_t _y) {}
static uint8_t background_pixel(uint16_t _x) {
    return 0;
}

static vhw_frame_fn before_frame = null_frame;
static vhw_frame_fn after_frame = null_frame;
static vhw_line_fn before_line = null_line;
static vhw_line_fn after_line = null_line;
static vhw_pixel_fn next_pixel = background_pixel;

static vhw_frame_fn user_before_frame = null_frame;
static vhw_frame_fn user_after_frame = null_frame;
static vhw_line_fn user_before_line = null_line;
static vhw_line_fn user_after_line = null_line;

void vhw_display_set_mode(struct vhw_display_mode mode) {
    before_frame = mode.before_frame ? mode.before_frame : null_frame;
    after_frame = mode.after_frame ? mode.after_frame : null_frame;
    before_line = mode.before_line ? mode.before_line : null_line;
    after_line = mode.after_line ? mode.after_line : null_line;
    next_pixel = mode.next_pixel ? mode.next_pixel : background_pixel;
}

void vhw_display_before_frame(vhw_frame_fn callback) {
    user_before_frame = callback ? callback : null_frame;
}

void vhw_display_before_line(vhw_line_fn callback) {
    user_before_line = callback ? callback : null_line;
}

void vhw_display_after_line(vhw_line_fn callback) {
    user_after_line = callback ? callback : null_line;
}

void vhw_display_after_frame(vhw_frame_fn callback) {
    user_after_frame = callback ? callback : null_frame;
}

void vhw_display_set_res(uint16_t w, uint16_t h) {
    resolution_w = w;
    resolution_h = h;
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
    user_before_frame();
    before_frame();
    for (int y = 0; y < resolution_h; y++) {
        user_before_line(y);
        before_line(y);
        uint32_t *row = (uint32_t*)&pixels[y*display->pitch];
        for (int x = 0; x < resolution_w; x++) {
            struct color c = vhw_palette(next_pixel(x));
            row[x] = SDL_MapRGB(fmt, NULL, c.r, c.g, c.b);
        }
        after_line(y);
        user_after_line(y);
    }
    after_frame();
    user_after_frame();
done:
    if (SDL_MUSTLOCK(display)) {
        SDL_UnlockSurface(display);
    }
    return display;
}
