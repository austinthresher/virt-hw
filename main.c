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

    vram_init(0x100000);
    ifb_reset_colors();
    ifb_set_framebuffer_size(1024, 1024);
    display_set_resolution(SCREEN_W, SCREEN_H);
    display_set_mode(ifb_pixel);

    for (int y = 0; y < ifb_framebuffer_h(); y++) {
        for (int x = 0; x < ifb_framebuffer_w(); x++) {
            ifb_write(x, y, (x ^ y) % 256);
        }
    }

    return SDL_APP_CONTINUE;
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