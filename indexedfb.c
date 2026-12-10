#include "indexedfb.h"
#include "ram.h"

static uint16_t framebuffer_w = 1024;
static uint16_t framebuffer_h = 1024;
static uint32_t framebuffer_addr = 0;
static uint16_t scroll_x = 0;
static uint16_t scroll_y = 0;

// Default palette is 3-3-2 bit RGB
static const uint8_t rs[] = { 0, 0x24, 0x49, 0x6D, 0x92, 0xB6, 0xDB, 0xFF };
static const uint8_t gs[] = { 0, 0x24, 0x49, 0x6D, 0x92, 0xB6, 0xDB, 0xFF };
static const uint8_t bs[] = { 0, 0x55, 0xAA, 0xFF };

static struct color colors[256] = {};

uint16_t ifb_framebuffer_w() { return framebuffer_w; }
uint16_t ifb_framebuffer_h() { return framebuffer_h; }
uint32_t ifb_framebuffer_addr() { return framebuffer_addr; }
uint16_t ifb_scroll_x() { return scroll_x; }
uint16_t ifb_scroll_y() { return scroll_y; }

struct color ifb_color(uint8_t col_idx) {
    return colors[col_idx];
}

void ifb_reset_colors() {
    for (int i = 0; i < 256; i++) {
        ifb_set_color(i, (struct color){rs[(i>>5)&7], gs[(i>>2)&7], bs[i&3]});
    }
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

void ifb_set_color(uint8_t col_idx, struct color col) {
    colors[col_idx] = col;
}

uint32_t ifb_pixel_address(uint16_t x, uint16_t y) {
    y = y % framebuffer_h;
    x = x % framebuffer_w;
    return framebuffer_addr + y * framebuffer_w + x;
}

uint8_t ifb_read(uint16_t x, uint16_t y) {
    return vram_read(ifb_pixel_address(x, y));
}

void ifb_write(uint16_t x, uint16_t y, uint8_t col_idx) {
    vram_write(ifb_pixel_address(x, y), col_idx);
}

struct color ifb_pixel(uint16_t x, uint16_t y) {
    return colors[ifb_read(x+scroll_x, y+scroll_y)];
}