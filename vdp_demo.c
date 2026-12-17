#include "vhw/display.h"
#include "vhw/mem.h"
#include "vhw/vdp.h"
#include "vhw/palette.h"

#include <SDL3/SDL_init.h>
#include <SDL3/SDL_stdinc.h>
#include <stdint.h>
#include <stdbool.h>

#define SCREEN_W 320
#define SCREEN_H 200

const char *app_title = "vdp demo";

static struct vhw_memory vram = vhw_NULL;

bool app_init() {
    vram = vhw_mem_alloc(0x10000);
    vhw_vdp_memory(vram);
    vhw_display_set_mode(vhw_vdp_mode());
    vhw_display_set_res(SCREEN_W, SCREEN_H);
    vhw_vdp_set_fg_addr(0x1000);
    vhw_vdp_set_fg_size(2, 2);
    vhw_vdp_set_fg_hscroll_mode(VHW_VDP_HSCROLL_CELL);
    vhw_vdp_set_fg_vscroll_mode(VHW_VDP_VSCROLL_CELL);
    vhw_vdp_set_fg_hscroll_addr(0x4000);
    vhw_vdp_set_fg_vscroll_addr(0x5000);

    vhw_vdp_write_pixels_at(1, 0, (struct vhw_pixels){.raw=0x00111100});
    vhw_vdp_write_pixels_at(1, 1, (struct vhw_pixels){.raw=0x01333310});
    vhw_vdp_write_pixels_at(1, 2, (struct vhw_pixels){.raw=0x13433431});
    vhw_vdp_write_pixels_at(1, 3, (struct vhw_pixels){.raw=0x13433431});
    vhw_vdp_write_pixels_at(1, 4, (struct vhw_pixels){.raw=0x13333331});
    vhw_vdp_write_pixels_at(1, 5, (struct vhw_pixels){.raw=0x13444431});
    vhw_vdp_write_pixels_at(1, 6, (struct vhw_pixels){.raw=0x01344310});
    vhw_vdp_write_pixels_at(1, 7, (struct vhw_pixels){.raw=0x00111100});
    vhw_vdp_write_fg_tile(0, 0, (struct vhw_tile_entry){.tile = 1, .pal = 0});
    vhw_vdp_write_fg_tile(1, 1, (struct vhw_tile_entry){.tile = 1, .pal = 1});

    return true;
}

SDL_AppResult app_update() {
    for (int i = 0; i < vhw_vdp_overlay_h(); i++) {
        uint16_t scroll = vhw_mem_read16(vram, 0x4000 + i * sizeof(uint16_t));
        if (i % 2 == 0) {
            scroll++;
        } else {
            scroll++;
        }
        vhw_mem_write16(vram, 0x4000 + i * sizeof(uint16_t), scroll);
    }
    for (int i = vhw_vdp_overlay_w()/2; i < vhw_vdp_overlay_w(); i++) {
        vhw_mem_write16(vram, 0x5000 + i * sizeof(uint16_t),
                        i - vhw_vdp_overlay_w()/2);
    }
    return SDL_APP_CONTINUE;
}

void app_exit() {
    vhw_display_free();
    vhw_mem_free(&vram);
}