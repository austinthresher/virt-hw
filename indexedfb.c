#include "indexedfb.h"

#include <stdlib.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_surface.h>


static struct SDL_Surface *display = NULL;
static struct SDL_Palette *palette = NULL;
static uint8_t *vram = NULL;
static uint32_t vram_size = 0;
static uint16_t display_w = 640;
static uint16_t display_h = 400;
static uint16_t framebuffer_w = 1024;
static uint16_t framebuffer_h = 1024;
static uint32_t framebuffer_addr = 0;
static uint16_t scroll_x = 0;
static uint16_t scroll_y = 0;

// Default palette is 3-3-2 bit RGB
static const uint8_t rs[] = { 0, 0x24, 0x49, 0x6D, 0x92, 0xB6, 0xDB, 0xFF };
static const uint8_t gs[] = { 0, 0x24, 0x49, 0x6D, 0x92, 0xB6, 0xDB, 0xFF };
static const uint8_t bs[] = { 0, 0x55, 0xAA, 0xFF };

static void ensure_palette() {
    if (!palette) {
        palette = SDL_CreatePalette(256);
        ifb_reset_colors();
    }
}

static void remake_display_surface() {
    SDL_DestroySurface(display);
    display = SDL_CreateSurface(display_w, display_h, SDL_PIXELFORMAT_INDEX8);
    ensure_palette();
    SDL_SetSurfacePalette(display, palette);
}

uint16_t ifb_display_w() { return display_w; }
uint16_t ifb_display_h() { return display_h; }
uint16_t ifb_framebuffer_w() { return framebuffer_w; }
uint16_t ifb_framebuffer_h() { return framebuffer_h; }
uint32_t ifb_framebuffer_addr() { return framebuffer_addr; }
uint16_t ifb_scroll_x() { return scroll_x; }
uint16_t ifb_scroll_y() { return scroll_y; }

uint8_t ifb_color_r(uint8_t col_idx) {
    return palette ? palette->colors[col_idx].r : 0;
}
uint8_t ifb_color_g(uint8_t col_idx) {
    return palette ? palette->colors[col_idx].g : 0;
}
uint8_t ifb_color_b(uint8_t col_idx) {
    return palette ? palette->colors[col_idx].b : 0;
}

void ifb_init(uint32_t size) {
    vram_size = size ? size : 1;
    vram = realloc(vram, vram_size);
    remake_display_surface();
}

void ifb_reset_colors() {
    if (!palette) {
        return ensure_palette();
    }
    for (int i = 0; i < 256; i++) {
        ifb_set_color(i, rs[(i>>5)&7], gs[(i>>2)&7], bs[i&3]);
    }
}

void ifb_set_display_resolution(uint16_t w, uint16_t h) {
    display_w = w;
    display_h = h;
    remake_display_surface();
}

void ifb_set_framebuffer_size(uint16_t w, uint16_t h) {
    framebuffer_w = w;
    framebuffer_h = h;
}

void ifb_set_framebuffer_address(uint32_t addr) {
    framebuffer_addr = addr;
}

void ifb_set_scroll(uint16_t x, uint16_t y) {
    scroll_x = x;
    scroll_y = y;
}

void ifb_set_scroll_x(uint16_t x) {
    scroll_x = x;
}

void ifb_set_scroll_y(uint16_t y) {
    scroll_y = y;
}

void ifb_set_color(uint8_t col_idx, uint8_t r, uint8_t g, uint8_t b) {
    if (!palette) {
        ensure_palette();
    }
    palette->colors[col_idx] = (SDL_Color){r, g, b, 255};
}

void ifb_vram_write(uint32_t addr, uint8_t val) {
    if (!vram) {
        return;
    }
    vram[addr % vram_size] = val;
}

uint8_t ifb_vram_read(uint32_t addr) {
    if (!vram) {
        return 0;
    }
    return vram[addr % vram_size];
}

uint32_t ifb_pixel_address(uint16_t x, uint16_t y) {
    if (!vram_size) {
        return 0;
    }
    y = y % framebuffer_h;
    x = x % framebuffer_w;
    return (framebuffer_addr + y * framebuffer_w + x) % vram_size;
}

uint8_t ifb_read_pixel(uint16_t x, uint16_t y) {
    if (!vram) {
        return 0;
    }
    y = y % framebuffer_h;
    x = x % framebuffer_w;
    return vram[(framebuffer_addr + y * framebuffer_w + x) % vram_size];
}

void ifb_write_pixel(uint16_t x, uint16_t y, uint8_t col_idx) {
    if (!vram) {
        return;
    }
    y = y % framebuffer_h;
    x = x % framebuffer_w;
    vram[(framebuffer_addr + y * framebuffer_w + x) % vram_size] = col_idx;
}

struct SDL_Surface *ifb_render() {
    if (!display) {
        remake_display_surface();
    }
    if (!vram) {
        return display;
    }
    if (SDL_MUSTLOCK(display)) {
        SDL_LockSurface(display);
    }
    uint8_t *px = (uint8_t*)display->pixels;
    if (!px) {
        goto done;
    }
    for (int y = 0; y < display_h; y++) {
        for (int x = 0; x < display_w; x++) {
            uint16_t row = (y + scroll_y) % framebuffer_h;
            uint16_t col = (x + scroll_x) % framebuffer_w;
            uint32_t addr = framebuffer_addr + framebuffer_w * row + col;
            px[y * display->pitch + x] = vram[addr % vram_size];
        }
    }
done:
    if (SDL_MUSTLOCK(display)) {
        SDL_UnlockSurface(display);
    }
    return display;
}

void ifb_free() {
    if (vram) {
        free(vram);
        vram = NULL;
        vram_size = 0;
    }
    if (display) {
        SDL_DestroySurface(display);
        display = NULL;
    }
    if (palette) {
        SDL_DestroyPalette(palette);
        palette = NULL;
    }
}
