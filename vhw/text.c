#include "text.h"
#include "font.h"

#include <string.h>

static struct vhw_memory vram = vhw_NULL;
static uint8_t columns = 80;
static uint32_t char_addr = 0;
static uint32_t attr_addr = 0;
static bool char_inter = false;
static bool attr_inter = false;
static bool double_x = false;
static bool double_y = false;
static uint8_t mono_bg = 0;
static uint8_t mono_fg = 7;
static bool monochrome = true;
static uint8_t fg_offset = 0;
static uint8_t bg_offset = 0;
static uint8_t char_w = 8;
static uint8_t char_h = 8;
static vhw_font_fn font_fn = vhw_font_default;
static uint32_t font_addr = 0;

void vhw_text_memory(struct vhw_memory mem) {
    vram = mem;
}

void vhw_text_set_columns(uint8_t cols) {
    columns = cols;
}

void vhw_text_set_char_addr(uint32_t addr, bool interleaved) {
    char_addr = addr;
    char_inter = interleaved;
}

void vhw_text_set_attr_addr(uint32_t addr, bool interleaved) {
    attr_addr = addr;
    attr_inter = interleaved;
}

uint32_t vhw_text_addr_of_char(uint8_t x, uint8_t y) {
    return char_addr + ((y*columns + x) << char_inter);
}

uint32_t vhw_text_addr_of_attr(uint8_t x, uint8_t y) {
    return attr_addr + ((y*columns + x) << attr_inter);
}

char vhw_text_read_char(uint8_t x, uint8_t y) {
    return vhw_mem_read(vram, vhw_text_addr_of_char(x, y));
}

uint8_t vhw_text_read_attr(uint8_t x, uint8_t y) {
    return vhw_mem_read(vram, vhw_text_addr_of_attr(x, y));
}

void vhw_text_write_char(uint8_t x, uint8_t y, char c) {
    vhw_mem_write(vram, vhw_text_addr_of_char(x, y), c);
}

void vhw_text_write_attr(uint8_t x, uint8_t y, uint8_t attr) {
    vhw_mem_write(vram, vhw_text_addr_of_attr(x, y), attr);
}

void vhw_text_write_char_attr(uint8_t x, uint8_t y, char c, uint8_t attr) {
    vhw_text_write_char(x, y, c);
    vhw_text_write_attr(x, y, attr);
}

void vhw_text_write_string(uint8_t x, uint8_t y, const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        vhw_text_write_char(x+i, y, str[i]);
    }
}

void vhw_text_write_string_attr(uint8_t x, uint8_t y, const char *str,
                                uint8_t attr) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        vhw_text_write_char_attr(x+i, y, str[i], attr);
    }
}

void vhw_text_set_double(bool x, bool y) {
    double_x = x;
    double_y = y;
}

void vhw_text_set_monochrome(uint8_t fg, uint8_t bg) {
    monochrome = true;
    mono_fg = fg;
    mono_bg = bg;
}

void vhw_text_set_color(uint8_t fg_off, uint8_t bg_off) {
    monochrome = false;
    fg_offset = fg_off;
    bg_offset = bg_off;
}

// Fonts can be up to 16 pixels wide.
void vhw_text_set_char_size(uint8_t width, uint8_t height) {
    char_w = width ? width : 1;
    char_h = height ? height : 1;
}

void vhw_text_set_font(vhw_font_fn fn) {
    font_fn = fn ? fn : vhw_font_default;
}

uint16_t vhw_text_vram_font(uint8_t ch, uint8_t row) {
    if (row >= char_h) return 0;
    uint32_t offset = (ch * char_h + row) << (char_w > 8);
    return vhw_mem_read16(vram, font_addr + offset);
}

void vhw_text_vram_font_set_addr(uint32_t addr) {
    font_addr = addr;
}

// Rendering state and mode definition

uint16_t char_x = 0; // x pos, in characters (char index)
uint16_t char_y = 0; // y pos, in characters (line index)
uint8_t px_y = 0; // y pixel offset within the current line
uint16_t char_pixels = 0; // shift register of pixels for the current char
uint8_t shift_counter = 0;
uint8_t cur_fg = 7;
uint8_t cur_bg = 0;


void vhw_text_mode_before_line(uint16_t y) {
    if (double_y) {
        y >>= 1;
    }
    px_y = y % char_h;
    char_y = y / char_h;
    char_x = -1;
    shift_counter = 0;
    if (monochrome) {
        cur_fg = mono_fg;
        cur_bg = mono_bg;
    }
}

static void next_char() {
    char_x++;
    uint8_t ch = vhw_text_read_char(char_x, char_y);
    char_pixels = font_fn(ch, px_y);
    if (!monochrome) {
        uint8_t attr = vhw_text_read_attr(char_x, char_y);
        cur_fg = fg_offset + (attr & 0xF);
        cur_bg = bg_offset + ((attr >> 4) & 0xF);
    }
}

uint8_t vhw_text_mode_next_pixel(uint16_t x) {
    if (shift_counter == 0) {
        next_char();
        shift_counter = char_w;
    }
    bool bit = char_pixels & (1 << (8*sizeof(char_pixels) - 1));
    if (double_x && (x & 1)) { // skip shifting on odd pixels for double width
        goto return_pixel;
    }
    char_pixels <<= 1;
    shift_counter--;

return_pixel:
    return bit ? cur_fg : cur_bg;
}

struct vhw_display_mode vhw_text_mode() {
    return (struct vhw_display_mode) {
        .before_line = vhw_text_mode_before_line,
        .next_pixel = vhw_text_mode_next_pixel
    };
}