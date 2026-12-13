#ifndef VHW_TYPES_H_
#define VHW_TYPES_H_

#include <stdint.h>

struct color {
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

typedef void (*vhw_frame_fn)();
typedef void (*vhw_line_fn)(uint16_t y);
typedef struct color (*vhw_pixel_fn)(uint16_t x);

// A display mode is a set of callbacks that together describe the process of
// rendering a frame in raster scan order. Each frame is a sequence of
// scanlines, and each scanline is a sequence of pixels. Within a frame, the
// indices for each function call will be strictly increasing: scanlines will
// always progress top to bottom and pixels will always progress left to right.
// The timing of these callbacks are roughly analogous to VBlank and HBlank.
// Any NULL callbacks will be skipped. The frame callbacks are the "outer"
// calls: before_frame is the very first call and after_frame is the very last.
struct vhw_display_mode {
    vhw_frame_fn before_frame; // End of VBlank
    vhw_frame_fn after_frame; // Start of VBlank
    vhw_line_fn before_line; // End of HBlank (including before the first line)
    vhw_line_fn after_line; // Start of HBlank (including after the last line)
    vhw_pixel_fn next_pixel; // Provides per-pixel colors within a scanline
};

#endif