// All video devices share a 256 color palette of 24-bit colors.
// Each device is free to interpret or constrain these indices as they please,
// but this provides a uniform interface so each device doesn't have its own
// slightly different implementation of effectively the same thing.

#ifndef VHW_PALETTE_H_
#define VHW_PALETTE_H_

#include "types.h"

#include <stdint.h>

// Resets any palette changes to the default startup palette, which is
// currently the 256 color XTerm palette:
// 0-15 are RGBI terminal colors (Blk R G Y Blu M C W) in normal and bright.
// 16-231 are a uniform 6x6x6 color cube.
// 232-255 are a 24 shade gradient from black to white.
void vhw_palette_defaults();

void vhw_palette_set(uint8_t pal_idx, struct color color);
struct color vhw_palette(uint8_t pal_idx);

#endif