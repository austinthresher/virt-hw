#include "vhw/display.h"
#include "vhw/mem.h"
#include "vhw/text.h"
#include "vhw/palette.h"

#include <SDL3/SDL_init.h>
#include <SDL3/SDL_stdinc.h>
#include <stdint.h>
#include <stdbool.h>

#define SCREEN_W 640
#define SCREEN_H 400

const char *app_title = "text demo";

static struct vhw_memory vram = vhw_NULL;

void room(int x, int y, int w, int h) {
    for (int i = 1; i < w; i++) {
        for (int j = 1; j < h; j++) {
            vhw_text_write_char_attr(x+i, y+j, '.', 0x02);
        }
    }
    for (int i = 0; i < w; i++) {
        vhw_text_write_char_attr(x+i, y, 0xCD, 0x06);
        vhw_text_write_char_attr(x+i, y+h, 0xCD, 0x06);
    }
    for (int i = 0; i < h; i++) {
        vhw_text_write_char_attr(x, y+i, 0xBA, 0x06);
        vhw_text_write_char_attr(x+w, y+i, 0xBA, 0x06);
    }
    vhw_text_write_char_attr(x, y, 0xC9, 0x06);
    vhw_text_write_char_attr(x+w, y, 0xBB, 0x06);
    vhw_text_write_char_attr(x, y+h, 0xC8, 0x06);
    vhw_text_write_char_attr(x+w, y+h, 0xBC, 0x06);
}

bool app_init() {
    vram = vhw_mem_alloc(0x10000);
    vhw_text_memory(vram);
    vhw_display_set_mode(vhw_text_mode());
    vhw_display_resize(SCREEN_W, SCREEN_H);
    vhw_text_set_char_addr(0, true);
    vhw_text_set_attr_addr(1, true);
    vhw_text_set_columns(80);
    vhw_text_set_double(false, true);
    vhw_text_set_color(0, 0);
    vhw_text_set_char_size(8, 8);

    // CGA Palette
    vhw_palette_set(0x1, (struct color){0x00, 0x00, 0xAA});
    vhw_palette_set(0x2, (struct color){0x00, 0xAA, 0x00});
    vhw_palette_set(0x3, (struct color){0x00, 0xAA, 0xAA});
    vhw_palette_set(0x4, (struct color){0xAA, 0x00, 0x00});
    vhw_palette_set(0x5, (struct color){0xAA, 0x00, 0xAA});
    vhw_palette_set(0x6, (struct color){0xAA, 0x55, 0x00});
    vhw_palette_set(0x7, (struct color){0xAA, 0xAA, 0xAA});
    vhw_palette_set(0x8, (struct color){0x55, 0x55, 0x55});
    vhw_palette_set(0x9, (struct color){0x55, 0x55, 0xFF});
    vhw_palette_set(0xA, (struct color){0x55, 0xFF, 0x55});
    vhw_palette_set(0xB, (struct color){0x55, 0xFF, 0xFF});
    vhw_palette_set(0xC, (struct color){0xFF, 0x55, 0x55});
    vhw_palette_set(0xD, (struct color){0xFF, 0x55, 0xFF});
    vhw_palette_set(0xE, (struct color){0xFF, 0xFF, 0x55});
    vhw_palette_set(0xF, (struct color){0xFF, 0xFF, 0xFF});

    vhw_text_write_string_attr(
        4, 0, "The slime scored an excellent hit on you!", 0x0F);
    vhw_text_write_string_attr(46, 0, "--More--", 0x70);
    room(30, 3, 7, 5);
    room(7, 9, 11, 7);
    vhw_text_write_char_attr(33, 6, 0x01, 0x0E);
    vhw_text_write_char_attr(32, 6, 'S', 0x0A);
    vhw_text_write_char_attr(34, 4, '*', 0x0E);
    vhw_text_write_char(34, 8, 0xCE);
    vhw_text_write_char(18, 10, 0xCE);
    vhw_text_write_char_attr(34, 9, 0xB2, 0x80);
    for (int i = 19; i < 35; i++) {
        vhw_text_write_char_attr(i, 10, 0xB2, 0x80);
    }
    vhw_text_write_char_attr(32, 11, 0xB2, 0x80);
    for (int i = 32; i < 41; i++) {
        vhw_text_write_char_attr(i, 12, 0xB2, 0x80);
    }
    vhw_text_write_string_attr(
        2, 23, "Level:5     Hits:39(40)    Str:16(16)    "
        "Gold:132    Armor:4    Guild Novice", 0x0E);
    return true;
}

SDL_AppResult app_update() {
    vhw_display_wait(vhw_display_render());
    return SDL_APP_CONTINUE;
}

void app_exit() {
    vhw_mem_free(&vram);
}