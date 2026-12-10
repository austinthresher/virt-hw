#ifndef VHW_TEXT_H_
#define VHW_TEXT_H_

#include "display.h"

#include <stdint.h>
#include <stdbool.h>

// todo: char data in vram, palette in vram, bg/fg colors, optional cursor

void text_set_columns(uint8_t cols);
void text_set_address(uint32_t addr);
char text_read_char(uint8_t x, uint8_t y);
void text_write_char(uint8_t x, uint8_t y, char c);
void text_write_string(uint8_t x, uint8_t y, const char *str);
void text_set_double(bool x, bool y);

struct color text_pixel(uint16_t x, uint16_t y);

#endif