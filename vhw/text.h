#ifndef VHW_TEXT_H_
#define VHW_TEXT_H_

#include "types.h"

#include <stdint.h>
#include <stdbool.h>

void vhw_text_set_columns(uint8_t cols);
void vhw_text_set_addr(uint32_t addr);
char vhw_text_read_char(uint8_t x, uint8_t y);
void vhw_text_write_char(uint8_t x, uint8_t y, char c);
void vhw_text_write_string(uint8_t x, uint8_t y, const char *str);
void vhw_text_double(bool x, bool y);
void vhw_text_monochrome(uint8_t bg, uint8_t fg);

struct vhw_display_mode vhw_text_mode();

void vhw_text_mode_before_line(uint16_t y);
uint8_t vhw_text_mode_next_pixel(uint16_t x);

#endif