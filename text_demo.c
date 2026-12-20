#include "vhw/display.h"
#include "vhw/mem.h"
#include "vhw/text.h"
#include "vhw/input.h"

#include <SDL3/SDL_init.h>
#include <SDL3/SDL_stdinc.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#define SCREEN_W 640
#define SCREEN_H 400

const char *app_title = "text demo";

static struct vhw_memory vram = vhw_NULL;

static uint8_t cx = 0;
static uint8_t cy = 0;

static void putch(char c) {
    if (c == '\b') {
        cx = cx ? cx - 1 : 0;
        vhw_text_write_char_attr(cx, cy, ' ', 0x07);
        return;
    }
    if (c == '\n' || c == '\r') {
        uint8_t y = cy;
        while (cy == y) { putch(' '); }
        return;
    }
    if (c == '\t') {
        putch(' ');
        while (cx % 8 != 0) {
            putch(' ');
        }
        return;
    }
    vhw_text_write_char_attr(cx++, cy, c, 0x07);
    if (cx >= 80) {
        cx = 0;
        cy++;
    }
}

static int getch() {
    SDL_Event ev;
    while (true) {
        while (vhw_input_dequeue_event(&ev)) {
            switch (ev.type) {
                case SDL_EVENT_QUIT:
                    return EOF;
                case SDL_EVENT_KEY_DOWN:
                    return SDL_GetKeyFromScancode(ev.key.scancode, ev.key.mod, false);
                default: break;
            }
        }
        // No more events, render to pass the time as we wait for more
        vhw_display_wait(vhw_display_render());
    }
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
    vhw_text_write_char_attr(0, 0, ' ', 0x20);
    return true;
}

// We can block indefinitely without the window going unresponsive!
SDL_AppResult app_update() {
    int c = getch();
    if (c == EOF) {
        return SDL_APP_SUCCESS;
    }
    vhw_text_write_attr(cx, cy, 0x07); // Erase old cursor
    if (SDL_isprint(c) || SDL_isspace(c) || c == '\b') {
        putch(c);
    } else {
        switch (c) {
            case SDLK_LEFT: cx = cx ? cx - 1 : cx; break;
            case SDLK_RIGHT: cx = cx < 79 ? cx + 1 : cx; break;
            case SDLK_UP: cy = cy ? cy - 1 : cy; break;
            case SDLK_DOWN: cy = cy < 24 ? cy + 1 : cy; break;
        }
    }
    vhw_text_write_attr(cx, cy, 0x27); // Update cursor
    vhw_display_wait(vhw_display_render());
    return SDL_APP_CONTINUE;
}

void app_exit() {
    vhw_mem_free(&vram);
}