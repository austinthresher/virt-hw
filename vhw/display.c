#include "display.h"
#include "palette.h"

#include <stddef.h>
#include <assert.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL_mutex.h>

// Do-nothing callbacks so we never try to call a null function pointer
static void null_frame() {}
static void null_line(uint16_t _y) {}
static uint8_t background_pixel(uint16_t _x) { return 0; }

static SDL_InitState init;
static SDL_Mutex *front_mutex = NULL;
static SDL_Mutex *back_mutex = NULL;

static SDL_Mutex *frame_mutex = NULL;
static SDL_Condition *frame_cond = NULL;

static SDL_Surface *front_buf = NULL;
static SDL_Surface *back_buf = NULL;
static uint64_t rendered_count = 0;
static uint64_t displayed_count = 0;

static uint16_t resolution_w = 640;
static uint16_t resolution_h = 400;

static vhw_frame_fn before_frame = null_frame;
static vhw_frame_fn after_frame = null_frame;
static vhw_line_fn before_line = null_line;
static vhw_line_fn after_line = null_line;
static vhw_pixel_fn next_pixel = background_pixel;

static vhw_frame_fn user_before_frame = null_frame;
static vhw_frame_fn user_after_frame = null_frame;
static vhw_line_fn user_before_line = null_line;
static vhw_line_fn user_after_line = null_line;

void vhw_display_set_mode(struct vhw_display_mode mode) {
    before_frame = mode.before_frame ? mode.before_frame : null_frame;
    after_frame = mode.after_frame ? mode.after_frame : null_frame;
    before_line = mode.before_line ? mode.before_line : null_line;
    after_line = mode.after_line ? mode.after_line : null_line;
    next_pixel = mode.next_pixel ? mode.next_pixel : background_pixel;
}

void vhw_display_before_frame(vhw_frame_fn callback) {
    user_before_frame = callback ? callback : null_frame;
}

void vhw_display_before_line(vhw_line_fn callback) {
    user_before_line = callback ? callback : null_line;
}

void vhw_display_after_line(vhw_line_fn callback) {
    user_after_line = callback ? callback : null_line;
}

void vhw_display_after_frame(vhw_frame_fn callback) {
    user_after_frame = callback ? callback : null_frame;
}

void vhw_display_resize(uint16_t w, uint16_t h) {
    resolution_w = w;
    resolution_h = h;
}

uint16_t vhw_display_w() {
    return resolution_w;
}

uint16_t vhw_display_h() {
    return resolution_h;
}

void vhw_display_init() {
    if (!SDL_ShouldInit(&init)) {
        return;
    }
    front_mutex = SDL_CreateMutex();
    back_mutex = SDL_CreateMutex();
    frame_mutex = SDL_CreateMutex();
    frame_cond = SDL_CreateCondition();
    SDL_SetInitialized(&init, true);
}

void vhw_display_free() {
    if (frame_mutex && frame_cond) {
        if (SDL_TryLockMutex(frame_mutex)) {
            displayed_count = UINT64_MAX;
            SDL_BroadcastCondition(frame_cond);
            SDL_UnlockMutex(frame_mutex);
        }
    }

    if (!SDL_ShouldQuit(&init)) {
        return;
    }

    SDL_LockMutex(front_mutex);
    if (front_buf) {
        SDL_DestroySurface(front_buf);
    }
    front_buf = NULL;
    SDL_UnlockMutex(front_mutex);

    SDL_LockMutex(back_mutex);
    if (back_buf) {
        SDL_DestroySurface(back_buf);
    }
    back_buf = NULL;
    SDL_UnlockMutex(back_mutex);

    if (front_mutex) {
        SDL_DestroyMutex(front_mutex);
        front_mutex = NULL;
    }

    if (back_mutex) {
        SDL_DestroyMutex(back_mutex);
        back_mutex = NULL;
    }

    if (frame_mutex) {
        SDL_DestroyMutex(frame_mutex);
        frame_mutex = NULL;
    }

    if (frame_cond) {
        SDL_DestroyCondition(frame_cond);
        frame_cond = NULL;
    }

    SDL_SetInitialized(&init, false);
}

uint64_t vhw_display_rendered_frame() {
    return rendered_count;
}

uint64_t vhw_display_displayed_frame() {
    return displayed_count;
}

void vhw_display_wait(uint64_t frame_number) {
    assert(frame_mutex != NULL);
    SDL_LockMutex(frame_mutex);
    while (displayed_count < frame_number) {
        SDL_WaitCondition(frame_cond, frame_mutex);
    }
    SDL_UnlockMutex(frame_mutex);
}

void vhw_display_notify(uint64_t frame_number) {
    // No assert here because we might hit this on cleanup
    SDL_LockMutex(frame_mutex);
    displayed_count = frame_number;
    SDL_BroadcastCondition(frame_cond);
    SDL_UnlockMutex(frame_mutex);
}

static void ensure_backbuffer() {   
    SDL_LockMutex(back_mutex);
    if (back_buf) {
        if (back_buf->w == resolution_w && back_buf->h == resolution_h) {
            goto unlock;
        }
        SDL_DestroySurface(back_buf);
    }
    back_buf = SDL_CreateSurface(resolution_w,
                                 resolution_h,
                                 SDL_PIXELFORMAT_XRGB8888);
unlock:
    SDL_UnlockMutex(back_mutex);
}

uint64_t vhw_display_render() {
    assert(back_mutex != NULL);
    assert(front_mutex != NULL);

    SDL_LockMutex(back_mutex);
    ensure_backbuffer();
    uint64_t ret = ++rendered_count;
    SDL_Surface *s = back_buf;
    if (SDL_MUSTLOCK(s)) {
        SDL_LockSurface(s);
    }
    const SDL_PixelFormatDetails *fmt = SDL_GetPixelFormatDetails(s->format);
    uint8_t *pixels = (uint8_t*)s->pixels;
    if (!pixels) {
        goto done;
    }
    user_before_frame();
    before_frame();
    for (int y = 0; y < resolution_h; y++) {
        user_before_line(y);
        before_line(y);
        uint32_t *row = (uint32_t*)&pixels[y*s->pitch];
        for (int x = 0; x < resolution_w; x++) {
            struct color c = vhw_palette(next_pixel(x));
            row[x] = SDL_MapRGB(fmt, NULL, c.r, c.g, c.b);
        }
        after_line(y);
        user_after_line(y);
    }
    after_frame();
    user_after_frame();
    if (SDL_MUSTLOCK(s)) {
        SDL_UnlockSurface(s);
    }
    SDL_LockMutex(front_mutex);
    back_buf = front_buf;
    front_buf = s;
    SDL_UnlockMutex(front_mutex);
done:
    SDL_UnlockMutex(back_mutex);
    return ret;
}

uint64_t vhw_display_update_texture(SDL_Texture *dst) {
    assert(front_mutex != NULL);
    SDL_LockMutex(front_mutex);
    uint64_t ret = rendered_count;
    if (front_buf) {
        SDL_UpdateTexture(dst, NULL, front_buf->pixels, front_buf->pitch);
    }
    SDL_UnlockMutex(front_mutex);
    return ret;
}

uint64_t vhw_display_update_surface(SDL_Surface *dst) {
    assert(front_mutex != NULL);
    SDL_LockMutex(front_mutex);
    uint64_t ret = rendered_count;
    if (front_buf) {
        SDL_BlitSurface(front_buf, NULL, dst, NULL);
    }
    SDL_UnlockMutex(front_mutex);
    return ret;
}
