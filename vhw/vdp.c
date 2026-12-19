#include "vdp.h"
#include "types.h"
#include "display.h"

#ifndef VHW_VDP_SCANLINE_SPRITE_LIMIT
#define VHW_VDP_SCANLINE_SPRITE_LIMIT 32
#endif

#ifndef VHW_VDP_MAX_SPRITES
#define VHW_VDP_MAX_SPRITES 128
#endif

uint8_t vhw_vdp_sprite_scanline_limit() {
    return (VHW_VDP_SCANLINE_SPRITE_LIMIT) & 0xFF;
}

uint8_t vhw_vdp_max_sprites() {
    return (VHW_VDP_MAX_SPRITES) & 0xFF;
}

static inline uint16_t next_pow(uint16_t n) {
    if (n <= 1) {
        return 1;
    }
    n--;
    n |= n >> 1;
    n |= n >> 2;
    n |= n >> 4;
    n |= n >> 8;
    n++;
    return n;
}


static struct vhw_memory vram = vhw_NULL;
static uint32_t sprite_addr = 0;
static uint32_t char_addr = 0;
static uint32_t fg_addr = 0;
static uint32_t bg_addr = 0;
static uint32_t overlay_addr = 0;
static uint32_t fg_hscroll_addr = 0;
static uint32_t bg_hscroll_addr = 0;
static uint32_t fg_vscroll_addr = 0;
static uint32_t bg_vscroll_addr = 0;
enum vhw_vdp_hscroll_mode fg_hscroll_mode = VHW_VDP_HSCROLL_NONE;
enum vhw_vdp_hscroll_mode bg_hscroll_mode = VHW_VDP_HSCROLL_NONE;
enum vhw_vdp_vscroll_mode fg_vscroll_mode = VHW_VDP_VSCROLL_NONE;
enum vhw_vdp_vscroll_mode bg_vscroll_mode = VHW_VDP_VSCROLL_NONE;
static uint8_t fg_w = 1;
static uint8_t fg_h = 1;
static uint8_t bg_w = 1;
static uint8_t bg_h = 1;
static uint16_t ov_left = 0;
static uint16_t ov_right = 0;
static uint16_t ov_top = 0;
static uint16_t ov_bot = 0;


void vhw_vdp_memory(struct vhw_memory mem) {
    vram = mem;
}

void vhw_vdp_set_sprite_addr(uint32_t addr) {
    sprite_addr = addr;
}

struct vhw_spr vhw_vdp_read_sprite(uint8_t id) {
    struct vhw_spr spr;
    spr.raw = vhw_mem_read64(vram, vhw_vdp_addr_of_sprite(id));
    return spr;
}

void vhw_vdp_write_sprite(uint8_t id, struct vhw_spr spr) {
    vhw_mem_write64(vram, vhw_vdp_addr_of_sprite(id), spr.raw);
}

uint32_t vhw_vdp_addr_of_sprite(uint8_t id) {
    return sprite_addr + sizeof(struct vhw_spr) * id;
}

void vhw_vdp_set_char_addr(uint32_t addr) {
    char_addr = addr;
}

void vhw_vdp_set_fg_addr(uint32_t addr) {
    fg_addr = addr;
}

void vhw_vdp_set_bg_addr(uint32_t addr) {
    bg_addr = addr;
}

void vhw_vdp_set_overlay_addr(uint32_t addr) {
    overlay_addr = addr;
}

void vhw_vdp_set_fg_size(uint8_t w, uint8_t h) {
    fg_w = next_pow(w);
    fg_h = next_pow(h);
}

void vhw_vdp_set_bg_size(uint8_t w, uint8_t h) {
    bg_w = next_pow(w);
    bg_h = next_pow(h);
}

uint16_t vhw_vdp_overlay_w() {
    return (vhw_display_w() + 7) / 8;
}

uint16_t vhw_vdp_overlay_h() {
    return (vhw_display_w() + 7) / 8;
}

uint16_t vhw_vdp_fg_w() {
    return fg_w;
}

uint16_t vhw_vdp_fg_h() {
    return fg_h;
}

uint16_t vhw_vdp_bg_w() {
    return bg_w;
}

uint16_t vhw_vdp_bg_h() {
    return bg_h;
}

void vhw_vdp_set_fg_hscroll_addr(uint32_t addr) {
    fg_hscroll_addr = addr;
}

void vhw_vdp_set_fg_hscroll_mode(enum vhw_vdp_hscroll_mode mode) {
    fg_hscroll_mode = mode;
}

void vhw_vdp_set_bg_hscroll_addr(uint32_t addr) {
    bg_hscroll_addr = addr;
}

void vhw_vdp_set_bg_hscroll_mode(enum vhw_vdp_hscroll_mode mode) {
    bg_hscroll_mode = mode;
}

void vhw_vdp_set_fg_vscroll_addr(uint32_t addr) {
    fg_vscroll_addr = addr;
}

void vhw_vdp_set_fg_vscroll_mode(enum vhw_vdp_vscroll_mode mode) {
    fg_vscroll_mode = mode;
}

void vhw_vdp_set_bg_vscroll_addr(uint32_t addr) {
    bg_vscroll_addr = addr;
}

void vhw_vdp_set_bg_vscroll_mode(enum vhw_vdp_vscroll_mode mode) {
    bg_vscroll_mode = mode;
}

uint32_t vhw_vdp_addr_of_tile(uint32_t tbl_addr, uint16_t w, uint16_t h,
                              uint8_t x, uint8_t y) {
    x &= w - 1;
    y &= h - 1;
    return tbl_addr + (y * w + x) * sizeof(struct vhw_tile_entry);
}

void vhw_vdp_write_tile(uint32_t addr, struct vhw_tile_entry te) {
    vhw_mem_write16(vram, addr, te.raw);
}

void vhw_vdp_write_tile_at(uint32_t tbl_addr, uint16_t w, uint16_t h,
                           uint8_t x, uint8_t y, struct vhw_tile_entry te) {
    vhw_mem_write16(vram, vhw_vdp_addr_of_tile(tbl_addr, w, h, x, y), te.raw);
}

void vhw_vdp_write_fg_tile(uint8_t x, uint8_t y, struct vhw_tile_entry te) {
    vhw_vdp_write_tile_at(fg_addr, fg_w, fg_h, x, y, te);
}

void vhw_vdp_write_bg_tile(uint8_t x, uint8_t y, struct vhw_tile_entry te) {
    vhw_vdp_write_tile_at(bg_addr, bg_w, bg_h, x, y, te);
}

void vhw_vdp_write_overlay_tile(uint8_t x, uint8_t y, struct vhw_tile_entry te) {
    uint16_t w = vhw_vdp_overlay_w();
    uint16_t h = vhw_vdp_overlay_h();
    vhw_vdp_write_tile_at(overlay_addr, w, h, x, y, te);
}

struct vhw_tile_entry vhw_vdp_read_tile(uint32_t addr) {
    struct vhw_tile_entry te;
    te.raw = vhw_mem_read16(vram, addr);
    return te;
}

struct vhw_tile_entry vhw_vdp_read_tile_at(uint32_t tbl_addr, uint16_t w,
                                           uint16_t h, uint8_t x, uint8_t y) {
    return vhw_vdp_read_tile(vhw_vdp_addr_of_tile(tbl_addr, w, h, x, y));
}

struct vhw_tile_entry vhw_vdp_read_fg_tile(uint8_t x, uint8_t y) {
    return vhw_vdp_read_tile_at(fg_addr, fg_w, fg_h, x, y);
}

struct vhw_tile_entry vhw_vdp_read_bg_tile(uint8_t x, uint8_t y) {
    return vhw_vdp_read_tile_at(bg_addr, bg_w, bg_h, x, y);
}

struct vhw_tile_entry vhw_vdp_read_overlay_tile(uint8_t x, uint8_t y) {
    uint16_t w = vhw_vdp_overlay_w();
    uint16_t h = vhw_vdp_overlay_h();
    return vhw_vdp_read_tile_at(overlay_addr, w, h, x, y);
}

uint32_t vhw_vdp_addr_of_pixel_row(uint16_t tile_idx, uint8_t row) {
    return char_addr + (tile_idx * 8 + row) * sizeof(struct vhw_pixels);
}

void vhw_vdp_write_pixels(uint32_t addr, struct vhw_pixels px) {
    vhw_mem_write32(vram, addr, px.raw);
}

void vhw_vdp_write_pixels_at(uint16_t tile, uint8_t row,
                             struct vhw_pixels px) {
    vhw_vdp_write_pixels(vhw_vdp_addr_of_pixel_row(tile, row), px);
}

struct vhw_pixels vhw_vdp_read_pixels(uint32_t addr) {
    struct vhw_pixels px;
    px.raw = vhw_mem_read32(vram, addr);
    return px;
}

struct vhw_pixels vhw_vdp_read_pixels_at(uint16_t tile, uint8_t row) {
    return vhw_vdp_read_pixels(vhw_vdp_addr_of_pixel_row(tile, row));
}

void vhw_vdp_set_overlay_region(uint16_t left, uint16_t right, uint16_t top,
                                uint16_t bot) {
    ov_left = left;
    ov_right = right;
    ov_top = top;
    ov_bot = bot;
}

// Rendering state and mode definition

// Consider making some of these public?

static uint16_t fg_hscroll_at(uint16_t px_y) {
    if (fg_vscroll_mode == VHW_VDP_VSCROLL_FULL) {
        px_y += vhw_mem_read16(vram, fg_vscroll_addr) & 7;
    }
    if (fg_hscroll_mode == VHW_VDP_HSCROLL_FULL) {
        return vhw_mem_read16(vram, fg_hscroll_addr);
    }
    if (fg_hscroll_mode == VHW_VDP_HSCROLL_CELL) {
        px_y /= 8;
        return vhw_mem_read16(vram, fg_hscroll_addr + px_y * sizeof(uint16_t));
    }
    if (fg_hscroll_mode == VHW_VDP_HSCROLL_LINE) {
        return vhw_mem_read16(vram, fg_hscroll_addr + px_y * sizeof(uint16_t));
    }
    return 0;
}

static uint16_t bg_hscroll_at(uint16_t px_y) {
    if (bg_vscroll_mode == VHW_VDP_VSCROLL_FULL) {
        px_y += vhw_mem_read16(vram, bg_vscroll_addr) & 7;
    }
    if (bg_hscroll_mode == VHW_VDP_HSCROLL_FULL) {
        return vhw_mem_read16(vram, bg_hscroll_addr);
    }
    if (bg_hscroll_mode == VHW_VDP_HSCROLL_CELL) {
        px_y /= 8;
        return vhw_mem_read16(vram, bg_hscroll_addr + px_y * sizeof(uint16_t));
    }
    if (bg_hscroll_mode == VHW_VDP_HSCROLL_LINE) {
        return vhw_mem_read16(vram, bg_hscroll_addr + px_y * sizeof(uint16_t));
    }
    return 0;
}

static uint16_t fg_vscroll_at(uint16_t px_x) {
    if (fg_vscroll_mode == VHW_VDP_VSCROLL_FULL) {
        return vhw_mem_read16(vram, fg_vscroll_addr);
    }
    if (fg_vscroll_mode == VHW_VDP_VSCROLL_CELL) {
        px_x /= 8;
        return vhw_mem_read16(vram, fg_vscroll_addr + px_x * sizeof(uint16_t));
    }
    return 0;
}

static uint16_t bg_vscroll_at(uint16_t px_x) {
    if (bg_vscroll_mode == VHW_VDP_VSCROLL_FULL) {
        return vhw_mem_read16(vram, bg_vscroll_addr);
    }
    if (bg_vscroll_mode == VHW_VDP_VSCROLL_CELL) {
        px_x /= 8;
        return vhw_mem_read16(vram, bg_vscroll_addr + px_x * sizeof(uint16_t));
    }
    return 0;
}

static uint16_t fg_plane_x(uint16_t screen_x, uint16_t screen_y) {
    uint16_t x_mask = fg_w * 8 - 1;
    return (screen_x + fg_hscroll_at(screen_y)) & x_mask;
}

static uint16_t fg_plane_y(uint16_t screen_x, uint16_t screen_y) {
    uint16_t y_mask = fg_h * 8 - 1;
    return (screen_y + fg_vscroll_at(screen_x)) & y_mask;
}

struct vhw_tile_entry fg_tile(uint16_t screen_x, uint16_t screen_y,
                              uint8_t *partial_x, uint8_t *row) {
    uint16_t plane_x = fg_plane_x(screen_x, screen_y);
    uint16_t plane_y = fg_plane_y(screen_x, screen_y);
    uint8_t tile_x = plane_x / 8;
    uint8_t tile_y = plane_y / 8;
    struct vhw_tile_entry t = vhw_vdp_read_fg_tile(tile_x, tile_y);
    *row = t.vflip ? 7 - (plane_y & 7) : plane_y & 7;
    *partial_x = t.hflip ? 7 - (plane_x & 7) : plane_x & 7;
    return t;
}

static uint16_t bg_plane_x(uint16_t screen_x, uint16_t screen_y) {
    uint16_t x_mask = bg_w * 8 - 1;
    return (screen_x + bg_hscroll_at(screen_y)) & x_mask;
}

static uint16_t bg_plane_y(uint16_t screen_x, uint16_t screen_y) {
    uint16_t y_mask = bg_h * 8 - 1;
    return (screen_y + bg_vscroll_at(screen_x)) & y_mask;
}

struct vhw_tile_entry bg_tile(uint16_t screen_x, uint16_t screen_y,
                              uint8_t *partial_x, uint8_t *row) {
    uint16_t plane_x = bg_plane_x(screen_x, screen_y);
    uint16_t plane_y = bg_plane_y(screen_x, screen_y);
    uint8_t tile_x = plane_x / 8;
    uint8_t tile_y = plane_y / 8;
    struct vhw_tile_entry t = vhw_vdp_read_bg_tile(tile_x, tile_y);
    *row = t.vflip ? 7 - (plane_y & 7) : plane_y & 7;
    *partial_x = t.hflip ? 7 - (plane_x & 7) : plane_x & 7;
    return t;
}

// TODO: overlay, sprites
static uint16_t line = 0;
void vhw_vdp_mode_before_line(uint16_t y) {
    line = y;
}

uint8_t vhw_vdp_mode_next_pixel(uint16_t x) {
    uint8_t fx, frow, bx, brow;
    struct vhw_tile_entry ftile = fg_tile(x, line, &fx, &frow);
    struct vhw_tile_entry btile = bg_tile(x, line, &bx, &brow);
    struct vhw_pixels fpx = vhw_vdp_read_pixels_at(ftile.tile, frow);
    struct vhw_pixels bpx = vhw_vdp_read_pixels_at(btile.tile, brow);
    uint8_t fcolor = (fpx.raw >> ((7 - fx) * 4)) & 0xF;
    uint8_t bcolor = (bpx.raw >> ((7 - bx) * 4)) & 0xF;
    if (bcolor && (!fcolor || ftile.prio < btile.prio)) {
        return bcolor + btile.pal * 16;
    }
    return fcolor ? fcolor + ftile.pal * 16 : 0;
}

struct vhw_display_mode vhw_vdp_mode() {
    return (struct vhw_display_mode) {
        .before_line = vhw_vdp_mode_before_line,
        .next_pixel = vhw_vdp_mode_next_pixel,
    };
}