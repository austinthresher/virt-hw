#include "vhw/display.h"
#include "vhw/mem.h"
#include "vhw/ifb.h"

#include <SDL3/SDL_init.h>
#include <SDL3/SDL_stdinc.h>
#include <stdint.h>
#include <stdbool.h>

#define SCREEN_W 640
#define SCREEN_H 400

const char *app_title = "framebuffer demo";

static struct vhw_memory vram = vhw_NULL;

bool app_init() {
    vram = vhw_mem_alloc(0x100000);
    vhw_ifb_memory(vram);

    vhw_display_resize(SCREEN_W, SCREEN_H);
    vhw_ifb_set_addr(0);
    vhw_display_set_mode(vhw_ifb_mode());

    // Write a test pattern that shows every palette color
    int sq = 8;
    vhw_ifb_set_size(16 * sq, 16 * sq);
    for (int y = 0; y < 16; y++) {
        for (int x = 0; x < 16; x++) {

            for (int ry = y * sq; ry < (y+1) * sq; ry++) {
                for (int rx = x * sq; rx < (x+1) * sq; rx++) {
                    vhw_ifb_write(rx, ry, y * 16 + x);
                }
            }
        }
    }

    return true;
}

SDL_AppResult app_update() {
    static int t = 0;
    t++; // Animate something so we can tell it's moving
    vhw_ifb_set_scroll(t, (uint16_t)(64 * SDL_sin(t / 50.0)));
    vhw_display_wait(vhw_display_render());
    return SDL_APP_CONTINUE;
}

void app_exit() {
    vhw_mem_free(&vram);
}