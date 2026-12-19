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
    vhw_vdp_set_fg_size(4, 4);
    vhw_vdp_set_fg_hscroll_mode(VHW_VDP_HSCROLL_CELL);
    vhw_vdp_set_fg_vscroll_mode(VHW_VDP_VSCROLL_FULL);
    vhw_vdp_set_fg_hscroll_addr(0x4000);
    vhw_vdp_set_fg_vscroll_addr(0x5000);
    vhw_vdp_set_bg_addr(0x6000);
    vhw_vdp_set_bg_size(2, 2);
    vhw_vdp_set_bg_hscroll_mode(VHW_VDP_HSCROLL_LINE);
    vhw_vdp_set_bg_vscroll_mode(VHW_VDP_VSCROLL_CELL);
    vhw_vdp_set_bg_hscroll_addr(0x4800);
    vhw_vdp_set_bg_vscroll_addr(0x5800);

    vhw_vdp_write_pixels_at(1, 0, (struct vhw_pixels){.raw=0x00111100});
    vhw_vdp_write_pixels_at(1, 1, (struct vhw_pixels){.raw=0x01333310});
    vhw_vdp_write_pixels_at(1, 2, (struct vhw_pixels){.raw=0x13333431});
    vhw_vdp_write_pixels_at(1, 3, (struct vhw_pixels){.raw=0x13443431});
    vhw_vdp_write_pixels_at(1, 4, (struct vhw_pixels){.raw=0x13333331});
    vhw_vdp_write_pixels_at(1, 5, (struct vhw_pixels){.raw=0x13444431});
    vhw_vdp_write_pixels_at(1, 6, (struct vhw_pixels){.raw=0x01344310});
    vhw_vdp_write_pixels_at(1, 7, (struct vhw_pixels){.raw=0x00111100});
    vhw_vdp_write_fg_tile(0, 0, (struct vhw_tile_entry){.tile = 1});
    vhw_vdp_write_fg_tile(2, 0, (struct vhw_tile_entry){.tile = 1});
    vhw_vdp_write_fg_tile(1, 1, (struct vhw_tile_entry){.tile = 1, .vflip = 1});
    vhw_vdp_write_fg_tile(3, 1, (struct vhw_tile_entry){.tile = 1, .vflip = 1});
    vhw_vdp_write_fg_tile(0, 2, (struct vhw_tile_entry){.tile = 1, .hflip = 1});
    vhw_vdp_write_fg_tile(2, 2, (struct vhw_tile_entry){.tile = 1, .hflip = 1});
    vhw_vdp_write_fg_tile(1, 3, (struct vhw_tile_entry){.tile = 1, .hflip = 1, .vflip = 1});
    vhw_vdp_write_fg_tile(3, 3, (struct vhw_tile_entry){.tile = 1, .hflip = 1, .vflip = 1});
    vhw_vdp_write_bg_tile(0, 0, (struct vhw_tile_entry){.tile = 1, .pal = 1, .prio = 0});
    vhw_vdp_write_bg_tile(1, 1, (struct vhw_tile_entry){.tile = 1, .pal = 1, .prio = 1});
    return true;
}

SDL_AppResult app_update() {
    static int timer = 0;
    // HScroll
    for (int i = 0; i < vhw_vdp_overlay_h(); i++) {
        uint16_t scroll = vhw_mem_read16(vram, 0x4000 + i * sizeof(uint16_t));
        if (i % 2 == 0) {
            scroll++;
        } else {
            scroll--;
        }
        vhw_mem_write16(vram, 0x4000 + i * sizeof(uint16_t), scroll);
    }
    for (int i = 0; i < vhw_display_h(); i++) {
        float delta = (timer/2.0 + i) * 0.1;
        int off = (int)(SDL_sin(delta) * 4);
        vhw_mem_write16(vram, 0x4800 + i * sizeof(uint16_t), off);
    }
    // VScroll
    for (int i = 0; i < vhw_vdp_overlay_w(); i++) {
        vhw_mem_write16(vram, 0x5800 + i * sizeof(uint16_t), i + (timer>>2));
    }
    vhw_mem_write16(vram, 0x5000, (timer >> 4) & 0xFFFF);
    // Rotate with flips
    timer++;
    for (int x = 0; x < 4; x++) {
        for (int y = 0; y < 4; y++) {
            if ((timer + (y*4+x)*4) & 0xF) continue;
            struct vhw_tile_entry t = vhw_vdp_read_fg_tile(x, y);
            if (t.tile == 0) continue;
            switch ((t.vflip << 1) | t.hflip) {
                case 0: t.hflip = 1; break;
                case 1: t.vflip = 1; break;
                case 2: t.vflip = 0; break;
                case 3: t.hflip = 0; break;
            }
            vhw_vdp_write_fg_tile(x, y, t);
        }
    }
    return SDL_APP_CONTINUE;
}

void app_exit() {
    vhw_display_free();
    vhw_mem_free(&vram);
}