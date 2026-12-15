#include "text.h"
#include "font.h"

#include <string.h>

static struct vhw_memory vram = vhw_NULL;
static uint8_t columns = 80;
static uint32_t base_addr = 0;
static bool double_x = false;
static bool double_y = false;
static uint8_t mono_bg = 0;
static uint8_t mono_fg = 7;
static bool monochrome = true;

void vhw_text_memory(struct vhw_memory mem) {
    vram = mem;
}

void vhw_text_set_columns(uint8_t cols) {
    columns = cols;
}

void vhw_text_set_addr(uint32_t addr) {
    base_addr = addr;
}

char vhw_text_read_char(uint8_t x, uint8_t y) {
    return vhw_mem_read(vram, base_addr + y*columns + x);
}

void vhw_text_write_char(uint8_t x, uint8_t y, char c) {
    vhw_mem_write(vram, base_addr + y*columns + x, c);
}

void vhw_text_write_string(uint8_t x, uint8_t y, const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        vhw_text_write_char(x+i, y, str[i]);
    }
}

void vhw_text_double(bool x, bool y) {
    double_x = x;
    double_y = y;
}

void vhw_text_monochrome(uint8_t bg, uint8_t fg) {
    mono_bg = bg;
    mono_fg = fg;
    monochrome = true;
}

// Rendering state and mode definition

// These will be configurable later, at least up to 8
const uint8_t char_w = 8;
const uint8_t char_h = 8;

uint16_t char_x = 0; // x pos, in characters (char index)
uint16_t char_y = 0; // y pos, in characters (line index)
uint8_t px_y = 0; // y pixel offset within the current line
uint8_t char_pixels = 0; // shift register of pixels for the current char
uint8_t shift_counter = 0;

void vhw_text_mode_before_line(uint16_t y) {
    if (double_y) {
        y >>= 1;
    }
    px_y = y % char_h;
    char_y = y / char_h;
    char_x = -1;
    shift_counter = 0;
}

uint8_t vhw_text_mode_next_pixel(uint16_t x) {
    if (shift_counter == 0) {
        char_x++;
        uint8_t ch = vhw_text_read_char(char_x, char_y);
        char_pixels = vhw_font_default(ch, px_y);
        shift_counter = 8;
    }
    bool bit = char_pixels & 0x80;
    if (double_x && (x & 1)) { // skip shifting on odd pixels for double width
        goto return_pixel;
    }
    char_pixels <<= 1;
    shift_counter--;

return_pixel:
    return bit ? mono_fg : mono_bg;
}

struct vhw_display_mode vhw_text_mode() {
    return (struct vhw_display_mode) {
        .before_line = vhw_text_mode_before_line,
        .next_pixel = vhw_text_mode_next_pixel
    };
}