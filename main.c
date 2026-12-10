#include "text.h"
#include <SDL3/SDL_hints.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL_video.h>
#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_timer.h>

#include "ram.h"
#include "display.h"
#include "indexedfb.h"


#define SCREEN_W 640
#define SCREEN_H 400
#define SCALING SDL_LOGICAL_PRESENTATION_INTEGER_SCALE
#define FPS_CAP "120"

struct color dual_mode(uint16_t x, uint16_t y);

SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;
SDL_Texture *texture = NULL;

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[]) {
    if (!SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO)) {
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer("demo",
                                     SCREEN_W * 2,
                                     SCREEN_H * 2,
                                     SDL_WINDOW_RESIZABLE,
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

    SDL_SetRenderVSync(renderer, SDL_RENDERER_VSYNC_ADAPTIVE);

    if (!SDL_SetHint(SDL_HINT_MAIN_CALLBACK_RATE, FPS_CAP)) {
        return SDL_APP_FAILURE;
    }
    texture = SDL_CreateTexture(renderer,
                                SDL_PIXELFORMAT_XRGB8888,
                                SDL_TEXTUREACCESS_STREAMING,
                                SCREEN_W,
                                SCREEN_H);

    if (!texture) {
        return SDL_APP_FAILURE;
    }
    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_PIXELART);

    vram_init(0x110000);
    ifb_set_address(0);
    text_set_address(0x100000);
    display_set_resolution(SCREEN_W, SCREEN_H);
    display_set_mode(dual_mode);
    ifb_set_size(1024, 1024);
    for (int y = 0; y < ifb_h(); y++) {
        for (int x = 0; x < ifb_w(); x++) {
            ifb_write(x, y, (x ^ y) % 256);
        }
    }
    text_set_columns(80);
    int y = (SCREEN_H - 64) / 16;
    for (int i = 0; i < 78; i++) {
        text_write_char(1+i, y*2 - 1, 0xC4);
    }
    text_write_char(0, y*2, 0xB3);
    text_write_char(79, y*2, 0xB3);
    text_write_char(0, y*2+1, 0xB3);
    text_write_char(79, y*2+1, 0xB3);
    for (int i = 0; i < 3; i++) {
        text_write_char(0, y+1+i, 0xB3);
        text_write_char(79, y+1+i, 0xB3);
    }
    text_write_char(0, y*2-1, 0xDA);
    text_write_char(79, y*2-1, 0xBF);
    text_write_string(1, y*2, "Name");
    text_write_string(14, y*2, "Class  AC  Hits  Status");
    text_write_string(42 + 1, y*2, "Name");
    text_write_string(42 + 14, y*2, "Class  AC  Hits  Status");
    text_write_string(1, y+1, "Crunch");
    text_write_string(14, y+1, "N-Fig   2    19  / 19  ");
    text_write_string(42 + 1, y+1, "Dorf");
    text_write_string(42 + 14, y+1, "N-Sam   0     5  / 23  ");
    text_write_string(1, y+2, "Pockets");
    text_write_string(14, y+2, "E-Thi   7    11  / 17  ");
    text_write_string(42 + 1, y+2, "Jorts");
    text_write_string(42 + 14, y+2, "E-Pri   6    12  / 15  ");
    text_write_string(1, y+3, "Tim");
    text_write_string(14, y+3, "E-Mag   9     7  / 8  ");
    text_write_string(42 + 1, y+3, "Fish");
    text_write_string(42 + 14, y+3, "N-Mag   8     0  DEAD");
    ifb_reset_colors();

    return SDL_APP_CONTINUE;
}

struct color dual_mode(uint16_t x, uint16_t y) {
    if (y >= display_h() - 16 * 3 - 8 * 3 + 2) {
        text_set_double(false, y >= display_h() - 16 * 3);
        return text_pixel(x, y);
    }
    return ifb_pixel(x, y);
}


SDL_AppResult SDL_AppIterate(void* appstate) {
    static int t = 0;
    t++;
    ifb_set_scroll(t, (uint16_t)(64 * SDL_sin(t / 50.0)));
    SDL_Surface *screen = display_render();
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
    display_free();
    ram_free();
}