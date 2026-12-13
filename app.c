#include "vhw/types.h"
#include "vhw/display.h"
#include "vhw/ram.h"
#include "vhw/ifb.h"
#include "vhw/text.h"

#include <SDL3/SDL_init.h>
#include <SDL3/SDL_stdinc.h>
#include <stdint.h>
#include <stdbool.h>

#define SCREEN_W 640
#define SCREEN_H 400

const char *app_title = "demo";

static const int double_height = 16 * 3;
static const int textbox_height = double_height + 8 * 3 + 2;
static bool text_mode = false;

void demo_before_line(uint16_t y) {
    if (y >= vhw_display_h() - textbox_height) {
        text_mode = true;
        vhw_text_double(false, y >= vhw_display_h() - double_height);
        return vhw_text_mode_before_line(y);
    }
    text_mode = false;
    return vhw_ifb_mode_before_line(y);
}

struct color demo_next_pixel(uint16_t x) {
    if (text_mode) {
        return vhw_text_mode_next_pixel(x);
    }
    return vhw_ifb_mode_next_pixel(x);
}

bool app_init() {
    vhw_display_set_res(SCREEN_W, SCREEN_H);
    vhw_display_set_mode((struct vhw_display_mode) {
        .before_line = demo_before_line,
        .next_pixel = demo_next_pixel
    });

    vhw_vram_init(0x110000);
    vhw_ifb_set_addr(0);
    vhw_text_set_addr(0x100000);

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

    // Set up some text content for the mid-frame swap
    vhw_text_set_columns(80);
    int y = (SCREEN_H - 64) / 16;
    for (int i = 0; i < 78; i++) {
        vhw_text_write_char(1+i, y*2 - 1, 0xC4);
    }
    vhw_text_write_char(0, y*2, 0xB3);
    vhw_text_write_char(79, y*2, 0xB3);
    vhw_text_write_char(0, y*2+1, 0xB3);
    vhw_text_write_char(79, y*2+1, 0xB3);
    for (int i = 0; i < 3; i++) {
        vhw_text_write_char(0, y+1+i, 0xB3);
        vhw_text_write_char(79, y+1+i, 0xB3);
    }
    vhw_text_write_char(0, y*2-1, 0xDA);
    vhw_text_write_char(79, y*2-1, 0xBF);
    vhw_text_write_string(1, y*2, "Name");
    vhw_text_write_string(14, y*2, "Class  AC  Hits  Status");
    vhw_text_write_string(42 + 1, y*2, "Name");
    vhw_text_write_string(42 + 14, y*2, "Class  AC  Hits  Status");
    vhw_text_write_string(1, y+1, "Crunch");
    vhw_text_write_string(14, y+1, "N-Fig   2    19  / 19  ");
    vhw_text_write_string(42 + 1, y+1, "Dorf");
    vhw_text_write_string(42 + 14, y+1, "N-Sam   0     5  / 23  ");
    vhw_text_write_string(1, y+2, "Pockets");
    vhw_text_write_string(14, y+2, "E-Thi   7    11  / 17  ");
    vhw_text_write_string(42 + 1, y+2, "Jorts");
    vhw_text_write_string(42 + 14, y+2, "E-Pri   6    12  / 15  ");
    vhw_text_write_string(1, y+3, "Tim");
    vhw_text_write_string(14, y+3, "E-Mag   9     7  / 8  ");
    vhw_text_write_string(42 + 1, y+3, "Fish");
    vhw_text_write_string(42 + 14, y+3, "N-Mag   8     0  DEAD");

    return true;
}

SDL_AppResult app_update() {
    static int t = 0;
    t++; // Animate something so we can tell it's moving
    vhw_ifb_set_scroll(t, (uint16_t)(64 * SDL_sin(t / 50.0)));
    return SDL_APP_CONTINUE;
}

void app_exit() {
    vhw_display_free();
    vhw_ram_free();
}