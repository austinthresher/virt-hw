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

uint16_t vhw_ifb_w() { return framebuffer_w; }
uint16_t vhw_ifb_h() { return framebuffer_h; }
uint32_t vhw_ifb_addr() { return framebuffer_addr; }
uint16_t vhw_ifb_scroll_x() { return scroll_x; }
uint16_t vhw_ifb_scroll_y() { return scroll_y; }

struct color vhw_ifb_color(uint8_t col_idx) {
    return colors[col_idx];
}

void vhw_ifb_reset_colors() {
    for (int i = 0; i < 256; i++) {
        vhw_ifb_set_color(i, (struct color){rs[(i>>5)&7], gs[(i>>2)&7], bs[i&3]});
    }
}

void vhw_ifb_set_size(uint16_t w, uint16_t h) {
    framebuffer_w = w;
    framebuffer_h = h;
}

void vhw_ifb_set_addr(uint32_t addr) {
    framebuffer_addr = addr;
}

void vhw_ifb_set_scroll(uint16_t x, uint16_t y) {
    scroll_x = x;
    scroll_y = y;
}

void vhw_ifb_set_scroll_x(uint16_t x) {
    scroll_x = x;
}

void vhw_ifb_set_scroll_y(uint16_t y) {
    scroll_y = y;
}

void vhw_ifb_scroll_dx(int16_t x) {
    scroll_x += x;
}

void vhw_ifb_scroll_dy(int16_t y) {
    scroll_y += y;
}

void vhw_ifb_set_color(uint8_t col_idx, struct color col) {
    colors[col_idx] = col;
}

uint32_t vhw_ifb_addr_of(uint16_t x, uint16_t y) {
    y = y % framebuffer_h;
    x = x % framebuffer_w;
    return framebuffer_addr + y * framebuffer_w + x;
}

uint8_t vhw_ifb_read(uint16_t x, uint16_t y) {
    return vhw_vram_read(vhw_ifb_addr_of(x, y));
}

void vhw_ifb_write(uint16_t x, uint16_t y, uint8_t col_idx) {
    vhw_vram_write(vhw_ifb_addr_of(x, y), col_idx);
}

struct color vhw_ifb_pixel(uint16_t x, uint16_t y) {
    return colors[vhw_ifb_read(x+scroll_x, y+scroll_y)];
}