#ifndef VHW_DISPLAY_H_
#define VHW_DISPLAY_H_

#include "types.h"

#include <stdint.h>
#include <stdbool.h>

typedef struct SDL_Surface SDL_Surface;
typedef struct SDL_Texture SDL_Texture;

void vhw_display_init();
void vhw_display_free();

void vhw_display_set_mode(struct vhw_display_mode mode);

// These callbacks, if provided, are called in addition to the mode callbacks.
// They're called before or after the mode callback, matching the name.
void vhw_display_before_frame(vhw_frame_fn callback);
void vhw_display_before_line(vhw_line_fn callback);
void vhw_display_after_line(vhw_line_fn callback);
void vhw_display_after_frame(vhw_frame_fn callback);

// This directly sets the size expected by the update functions below.
// This won't take effect until the next call to vhw_display_render.
void vhw_display_resize(uint16_t w, uint16_t h);

uint16_t vhw_display_w();
uint16_t vhw_display_h();

// This counter increments for every call to vhw_display_render
uint64_t vhw_display_rendered_frame();
// This is the last frame number passed to vhw_display_notify
uint64_t vhw_display_displayed_frame();

// These allow synchronizing other threads with the true framerate. For these
// to work, the main thread must call vhw_display_notify after it has updated
// the (real) screen. Another thread may call vhw_display_wait to block until
// the most recent frame has been presented.
// Example where the state of the display is updated on a separate thread:
// logic thread:
//  vhw_display_wait(vhw_display_render());
// main thread:
//  uint64_t frame_num = vhw_display_update_texture(texture);
//  draw_texture_to_window(texture);
//  vhw_display_notify(frame_num);

void vhw_display_wait(uint64_t frame_number);
void vhw_display_notify(uint64_t frame_number);

// The following functions coordinate access to the internal display surfaces
// with mutexes, so only one thread can be executing any of these at the same
// time.

// Updates the internal display surface. The result isn't externally visible
// until vhw_display_update_texture or vhw_display_update_surface are called.
// This function is where the display mode callbacks are used; they will run
// on the same thread. Returns the rendered frame count.
uint64_t vhw_display_render();

// These assume the destination is already the same size as the display and
// that vhw_display_render has been called at least once. Returns the displayed
// frame count.

// Acquire the display surface mutex and copy its contents to the provided
// texture. Per SDL, this should only be called on the main thread.
uint64_t vhw_display_update_texture(SDL_Texture *texture);

// Acquire the display surface mutex and blit it to the provided surface. This
// should be safe to call from any thread.
uint64_t vhw_display_update_surface(SDL_Surface *surface);

#endif