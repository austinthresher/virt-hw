#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_timer.h>
#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL_video.h>

#include "vhw/ram.h"
#include "vhw/display.h"
#include "vhw/ifb.h"
#include "vhw/text.h"


#define SCREEN_W 640
#define SCREEN_H 400
#define SCALING SDL_LOGICAL_PRESENTATION_INTEGER_SCALE
#define FPS_CAP "120"


SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;
SDL_Texture *texture = NULL;


bool ensure_texture(int w, int h) {
    if (!renderer) {
        return false;
    }
    if (texture && texture->w == w && texture->h == h) {
        return true;
    }
    SDL_DestroyTexture(texture);
    texture = SDL_CreateTexture(
        renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING, w, h);
    if (!texture) {
        return false;
    }
    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
    return true;
}

struct color dual_mode(uint16_t x, uint16_t y);

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[]) {
    if (!SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO)) {
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("demo",
                                     SCREEN_W * 2,
                                     SCREEN_H * 2,
                                     SDL_WINDOW_RESIZABLE |
                                     SDL_WINDOW_HIGH_PIXEL_DENSITY,
                                     &window,
                                     &renderer)) {
        return SDL_APP_FAILURE;
    }

    SDL_SetWindowPosition(window,
                          SDL_WINDOWPOS_CENTERED,
                          SDL_WINDOWPOS_CENTERED);

    if (!SDL_SetRenderLogicalPresentation(renderer,
                                          SCREEN_W,
                                          SCREEN_H,
                                          SCALING)) {
        return SDL_APP_FAILURE;
    }

    SDL_SetRenderVSync(renderer, 1);

    if (!SDL_SetHint(SDL_HINT_MAIN_CALLBACK_RATE, FPS_CAP)) {
        return SDL_APP_FAILURE;
    }

    vhw_vram_init(0x110000);
    vhw_ifb_set_addr(0);
    vhw_text_set_addr(0x100000);
    vhw_display_set_res(SCREEN_W, SCREEN_H);
    vhw_display_set_pixel_fn(dual_mode);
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

    return SDL_APP_CONTINUE;
}


struct color dual_mode(uint16_t x, uint16_t y) {
    if (y >= vhw_display_h() - 16 * 3 - 8 * 3 + 2) {
        vhw_text_double(false, y >= vhw_display_h() - 16 * 3);
        return vhw_text_pixel(x, y);
    }
    return vhw_ifb_pixel(x, y);
}


SDL_AppResult SDL_AppIterate(void* appstate) {
    // Animate something so we can tell it's moving
    static int t = 0;
    t++;
    vhw_ifb_set_scroll(t, (uint16_t)(64 * SDL_sin(t / 50.0)));

    // Render the virtual display to the actual screen
    if (!ensure_texture(vhw_display_w(), vhw_display_h())) {
        return SDL_APP_FAILURE;
    }
    SDL_Surface *screen = vhw_display_render();
    SDL_UpdateTexture(texture, NULL, screen->pixels, screen->pitch);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
    switch (event->type) {
        case SDL_EVENT_QUIT:
            return SDL_APP_SUCCESS;

        case SDL_EVENT_KEY_DOWN:
            if (event->key.key == SDLK_ESCAPE) {
                return SDL_APP_SUCCESS;
            }
            break;
    }
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* appstate, SDL_AppResult result) {
    if (result == SDL_APP_FAILURE) {
        SDL_Log("Error: %s", SDL_GetError());
    }
    if (texture) {
        SDL_DestroyTexture(texture);
    }
    if (renderer) {
        SDL_DestroyRenderer(renderer);
    }
    if (window) {
        SDL_DestroyWindow(window);
    }
    vhw_display_free();
    vhw_ram_free();
}