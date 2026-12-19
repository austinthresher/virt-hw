// Console-style Video Display Processor / Picture Processing Unit

#ifndef VHW_VDP_H_
#define VHW_VDP_H_

#include "mem.h"

#include <stdint.h>
#include <stdbool.h>

// Rough idea: Genesis-style with a 3rd limited layer, like SNES Mode 1
// 3x 16 color layers, foreground A, background B, overlay C
// C can only be very back or very front, no scrolling.
// Window registers set where on the screen C is active.
// genesis-style sprite + bg + tile prio
// maybe palette options are per-layer? i.e. palette 1 on A doesn't have to be the same as palette 1 on B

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
        // This order matches a little-endian 32-bit hex constant,
        // like 0xABCD1234, where A is the leftmost pixel and 4 the rightmost.
        // This makes the byte order kind of awkward; data[0].right is the
        // rightmost and data[3].left the leftmost.
        struct {
            uint8_t p7 : 4;
            uint8_t p6 : 4;
            uint8_t p5 : 4;
            uint8_t p4 : 4;
            uint8_t p3 : 4;
            uint8_t p2 : 4;
            uint8_t p1 : 4;
            uint8_t p0 : 4;
        };
        union {
            struct {
                uint8_t right : 4;
                uint8_t left : 4;
            };
            uint8_t raw;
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

void vhw_vdp_memory(struct vhw_memory vram);

// Sprite table location
void vhw_vdp_set_sprite_addr(uint32_t addr);
// Whole sprite table entries
struct vhw_spr vhw_vdp_read_sprite(uint8_t id);
void vhw_vdp_write_sprite(uint8_t id, struct vhw_spr spr);
uint32_t vhw_vdp_addr_of_sprite(uint8_t id);

// Character data base address (raw tile pixels)
void vhw_vdp_set_char_addr(uint32_t addr);
// FG / BG / overlay plane nametables
void vhw_vdp_set_fg_addr(uint32_t addr);
void vhw_vdp_set_bg_addr(uint32_t addr);
void vhw_vdp_set_overlay_addr(uint32_t addr);

// Nametable dimensions in tiles.
// Rounds to the next power of 2 to a max of 256.
void vhw_vdp_set_fg_size(uint8_t w, uint8_t h);
void vhw_vdp_set_bg_size(uint8_t w, uint8_t h);

// The overlay plane is always display-sized.
uint16_t vhw_vdp_overlay_w();
uint16_t vhw_vdp_overlay_h();

// Also in tiles
uint16_t vhw_vdp_fg_w();
uint16_t vhw_vdp_fg_h();
uint16_t vhw_vdp_bg_w();
uint16_t vhw_vdp_bg_h();

// Location of a uint16 array of the appropriate length for the scroll mode
void vhw_vdp_set_fg_hscroll_addr(uint32_t addr);
void vhw_vdp_set_fg_hscroll_mode(enum vhw_vdp_hscroll_mode mode);

void vhw_vdp_set_bg_hscroll_addr(uint32_t addr);
void vhw_vdp_set_bg_hscroll_mode(enum vhw_vdp_hscroll_mode mode);

void vhw_vdp_set_fg_vscroll_addr(uint32_t addr);
void vhw_vdp_set_fg_vscroll_mode(enum vhw_vdp_vscroll_mode mode);

void vhw_vdp_set_bg_vscroll_addr(uint32_t addr);
void vhw_vdp_set_bg_vscroll_mode(enum vhw_vdp_vscroll_mode mode);

// Assumes w and h are always powers of 2
uint32_t vhw_vdp_addr_of_tile(uint32_t tbl_addr, uint16_t w, uint16_t h,
                              uint8_t x, uint8_t y);

void vhw_vdp_write_tile(uint32_t addr, struct vhw_tile_entry te);
void vhw_vdp_write_tile_at(uint32_t tbl_addr, uint16_t w, uint16_t h,
                           uint8_t x, uint8_t y, struct vhw_tile_entry te);
void vhw_vdp_write_fg_tile(uint8_t x, uint8_t y, struct vhw_tile_entry te);
void vhw_vdp_write_bg_tile(uint8_t x, uint8_t y, struct vhw_tile_entry te);
void vhw_vdp_write_overlay_tile(uint8_t x, uint8_t y,
                                struct vhw_tile_entry te);

struct vhw_tile_entry vhw_vdp_read_tile(uint32_t addr);
struct vhw_tile_entry vhw_vdp_read_tile_at(uint32_t tbl_addr, uint16_t w,
                                           uint16_t h, uint8_t x, uint8_t y);
struct vhw_tile_entry vhw_vdp_read_fg_tile(uint8_t x, uint8_t y);
struct vhw_tile_entry vhw_vdp_read_bg_tile(uint8_t x, uint8_t y);
struct vhw_tile_entry vhw_vdp_read_overlay_tile(uint8_t x, uint8_t y);

// Returns char_addr + (tile_idx * 8 + row) * sizeof(8 pixels)
uint32_t vhw_vdp_addr_of_pixel_row(uint16_t tile, uint8_t row);

// Write 8 pixels of character / tile data
void vhw_vdp_write_pixels(uint32_t addr, struct vhw_pixels px);
void vhw_vdp_write_pixels_at(uint16_t tile, uint8_t row, struct vhw_pixels px);
struct vhw_pixels vhw_vdp_read_pixels(uint32_t addr);
struct vhw_pixels vhw_vdp_read_pixels_at(uint16_t tile, uint8_t row);

// Read the limits that were configured at compile-time
uint8_t vhw_vdp_sprite_scanline_limit();
uint8_t vhw_vdp_max_sprites();

// Screen-space rectangle where overlay is enabled, right and bot noninclusive.
void vhw_vdp_set_overlay_region(uint16_t left, uint16_t right, uint16_t top,
                                uint16_t bot);

// future todo: 16x16 tile mode, maybe layer palettes?

struct vhw_display_mode vhw_vdp_mode();

#endif