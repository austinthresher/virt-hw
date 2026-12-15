#include "ifb.h"

static struct vhw_memory vram = vhw_NULL;
static uint16_t framebuffer_w = 1024;
static uint16_t framebuffer_h = 1024;
static uint32_t framebuffer_addr = 0;
static uint16_t scroll_x = 0;
static uint16_t scroll_y = 0;

void vhw_ifb_memory(struct vhw_memory mem) {
    vram = mem;
}

uint16_t vhw_ifb_w() { return framebuffer_w; }
uint16_t vhw_ifb_h() { return framebuffer_h; }
uint32_t vhw_ifb_addr() { return framebuffer_addr; }
uint16_t vhw_ifb_scroll_x() { return scroll_x; }
uint16_t vhw_ifb_scroll_y() { return scroll_y; }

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

uint32_t vhw_ifb_addr_of(uint16_t x, uint16_t y) {
    y = y % framebuffer_h;
    x = x % framebuffer_w;
    return framebuffer_addr + y * framebuffer_w + x;
}

uint8_t vhw_ifb_read(uint16_t x, uint16_t y) {
    return vhw_mem_read(vram, vhw_ifb_addr_of(x, y));
}

void vhw_ifb_write(uint16_t x, uint16_t y, uint8_t col_idx) {
    vhw_mem_write(vram, vhw_ifb_addr_of(x, y), col_idx);
}

// Rendering state and mode definition

static uint16_t cur_y = 0;

void vhw_ifb_mode_before_line(uint16_t y) {
    cur_y = y;
}

uint8_t vhw_ifb_mode_next_pixel(uint16_t x) {
    return vhw_ifb_read(x+scroll_x, cur_y+scroll_y);
}

struct vhw_display_mode vhw_ifb_mode() {
    return (struct vhw_display_mode) {
        .before_line = vhw_ifb_mode_before_line,
        .next_pixel = vhw_ifb_mode_next_pixel
    };
}
