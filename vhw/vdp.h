// Console-style Video Display Processor / Picture Processing Unit

#ifndef VHW_VDP_H_
#define VHW_VDP_H_

#include "mem.h"

#include <stdint.h>
#include <stdbool.h>

// Rough idea: Genesis-style with a 3rd 4 color layer, like SNES Mode 1
// 2x 16 color layers, foreground A & background B, plus 1x 4 color layer C
// C can only be very back or very front
// C scrolling: none? horizontal or vertical only?
// Maybe C _is_ the window region; instead of scrolling, it has start and end bounds
// genesis-style sprite + bg + tile prio. C is either always in front or always behind sprites, no other special case
// maybe palette options are per-layer? i.e. palette 1 on A doesn't have to be the same as palette 1 on B
// 4 colors is weird for C, it's the only thing with a different pixel format. Figure something out.

struct vhw_spr_coord {
    union {
        struct {
            uint16_t pos : 15;
            uint16_t flip : 1;
        };
        uint16_t raw;
    };
};

struct vhw_spr_attr {
    union {
        struct {
            union {
                struct {
                    uint8_t hsize : 3;
                    uint8_t hdoub : 1;
                    uint8_t vsize : 3;
                    uint8_t vdoub : 1;
                    uint8_t link;
                };
                uint16_t raw0;
            };
            union {
                struct {
                    uint16_t tile : 11;
                    uint16_t pal : 4; // Sprites get 16x 16 color palettes
                    uint16_t prio : 1;
                };
                uint16_t raw1;
            };
        };
        uint32_t raw;
    };
};         

struct vhw_spr {
    union {
        struct {
            struct vhw_spr_coord y;
            struct vhw_spr_coord x;
            struct vhw_spr_attr attr;
        };
        uint64_t raw;
    };
};

struct vhw_pixels {
    union {
        struct {
            uint8_t p1 : 4;
            uint8_t p0 : 4;
            uint8_t p3 : 4;
            uint8_t p2 : 4;
            uint8_t p5 : 4;
            uint8_t p4 : 4;
            uint8_t p7 : 4;
            uint8_t p6 : 4;
        };
        struct {
            uint8_t right : 4;
            uint8_t left : 4;
        } data[4];
        uint32_t raw;
    };
};

struct vhw_char {
    union {
        struct vhw_pixels rows[8];
        uint64_t raw[4];
    };
};

struct vhw_tile_entry {
    union {
        struct {
            uint16_t tile : 11;
            uint16_t hflip : 1;
            uint16_t vflip : 1;
            uint16_t pal : 2; // BGs get 4x 16 color palettes
            uint16_t prio : 1;
        };
        uint16_t raw;
    };
};

void vhw_vdp_memory(struct vhw_memory vram);

// Sprite table location
void vhw_vdp_set_sprite_addr(uint32_t addr, uint8_t max_sprites);
// Whole sprite table entries
struct vhw_spr vhw_vdp_read_sprite(uint8_t id);
void vhw_vdp_write_sprite(uint8_t id, struct vhw_spr spr);

// Character data base address (raw tile pixels)
void vhw_vdp_set_char_addr(uint32_t addr);
// FG / BG plane nametables
void vhw_vdp_set_fg_addr(uint32_t addr);
void vhw_vdp_set_bg_addr(uint32_t addr);
// Nametable dimensions in tiles. Rounds to the next power of 2 to a max of 256
void vhw_vdp_set_fg_size(uint8_t w, uint8_t h);
void vhw_vdp_set_bg_size(uint8_t w, uint8_t h);

void vhw_vdp_write_tile(uint32_t tbl_addr, uint8_t tbl_w, uint8_t tbl_h,
                        uint8_t x, uint8_t y, struct vhw_tile_entry te);
void vhw_vdp_write_fg_tile(uint8_t x, uint8_t y, struct vhw_tile_entry te);
void vhw_vdp_write_bg_tile(uint8_t x, uint8_t y, struct vhw_tile_entry te);

uint32_t vhw_vdp_addr_of_row(uint16_t tile_idx, uint8_t row);

// Write 8 pixels of character / tile data
void vhw_vdp_write_pixels(uint32_t addr, struct vhw_pixels px);

void vhw_vdp_set_sprites_enabled(bool on);
void vhw_vdp_set_fg_enabled(bool on);
void vhw_vdp_set_bg_enabled(bool on);

void vhw_vdp_set_fg_16_tiles(bool on); // 16x16 tiles
void vhw_vdp_set_bg_16_tiles(bool on);

enum vhw_vdp_hscroll_mode {
    VHW_VDP_HSCROLL_NONE,
    VHW_VDP_HSCROLL_FULL,
    VHW_VDP_HSCROLL_CELL,
    VHW_VDP_HSCROLL_LINE
};

enum vhw_vdp_vscroll_mode {
    VHW_VDP_VSCROLL_NONE,
    VHW_VDP_VSCROLL_FULL,
    VHW_VDP_VSCROLL_CELL
};

void vhw_vdp_set_fg_hscroll_addr(uint32_t addr);
void vhw_vdp_set_fg_hscroll_mode(enum vhw_vdp_hscroll_mode mode);

void vhw_vdp_set_bg_hscroll_addr(uint32_t addr);
void vhw_vdp_set_bg_hscroll_mode(enum vhw_vdp_hscroll_mode mode);

void vhw_vdp_set_fg_vscroll_addr(uint32_t addr);
void vhw_vdp_set_fg_vscroll_mode(enum vhw_vdp_vscroll_mode mode);

void vhw_vdp_set_bg_vscroll_addr(uint32_t addr);
void vhw_vdp_set_bg_vscroll_mode(enum vhw_vdp_vscroll_mode mode);

void vhw_vdp_set_first_sprite(uint8_t id);
void vhw_vdp_set_sprite_scanline_limit(uint8_t lim);

// todo: window plane, maybe layer palettes

struct vhw_display_mode vhw_vdp_mode();

#endif