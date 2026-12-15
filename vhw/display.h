#ifndef VHW_DISPLAY_H_
#define VHW_DISPLAY_H_

#include "types.h"

#include <stdint.h>

struct SDL_Surface;

void vhw_display_set_mode(struct vhw_display_mode mode);

// These callbacks, if provided, are called in addition to the mode callbacks.
// They're called before or after the mode callback, matching the name.
void vhw_display_before_frame(vhw_frame_fn callback);
void vhw_display_before_line(vhw_line_fn callback);
void vhw_display_after_line(vhw_line_fn callback);
void vhw_display_after_frame(vhw_frame_fn callback);

// This directly sets the size of the surface returned by vhw_display_render
void vhw_display_set_res(uint16_t w, uint16_t h);

uint16_t vhw_display_w();
uint16_t vhw_display_h();
void vhw_display_free();

// Don't free this surface manually, let vhw_display_free() handle it.
// This is where the display mode callbacks are actually called.
struct SDL_Surface *vhw_display_render();

#endif