#include "text.h"
#include "font.h"
#include "ram.h"

#include <string.h>

static uint8_t columns = 80;
static uint32_t base_addr = 0;
static bool double_x = false;
static bool double_y = false;

void vhw_text_set_columns(uint8_t cols) {
    columns = cols;
}

void vhw_text_set_addr(uint32_t addr) {
    base_addr = addr;
}

char vhw_text_read_char(uint8_t x, uint8_t y) {
    return vhw_vram_read(base_addr + y*columns + x);
}

void vhw_text_write_char(uint8_t x, uint8_t y, char c) {
    vhw_vram_write(base_addr + y*columns + x, c);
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

struct color vhw_text_pixel(uint16_t x, uint16_t y) {
    if (double_x) {
        x >>= 1;
    }
    if (double_y) {
        y >>= 1;
    }
    uint8_t ch = vhw_text_read_char(x >> 3, y >> 3);
    uint8_t row = vhw_font_default(ch, y);
    if ((row >> (7 - (x & 7))) & 1) {
        return (struct color) { 0xFF, 0xFF, 0xFF };
    }
    return (struct color) { 0, 0, 0 };
}