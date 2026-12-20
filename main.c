#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "vhw/display.h"
#include "vhw/input.h"

#include <stdbool.h>

#define FPS_CAP "120"
#define SCALING SDL_LOGICAL_PRESENTATION_INTEGER_SCALE
#define ZOOM 2

// These are kept separate in app.c so that this file can focus entirely on SDL
bool app_init();
SDL_AppResult app_update();
void app_exit();
extern const char *app_title;

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static SDL_Texture *texture = NULL;
static bool called_app_init = false;

// Make sure the screen texture always matches the virtual display size
static bool ensure_texture(int w, int h) {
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


SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[]) {
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");

    if (!SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        return SDL_APP_FAILURE;
    }

    vhw_display_init();
    vhw_input_init();

    called_app_init = true;
    // Set a generic error message just in case app_init() doesn't
    SDL_SetError("app_init() failed");
    if (!app_init()) {
        return SDL_APP_FAILURE;
    }

    // We expect app_init to set the virtual display size
    if (!SDL_CreateWindowAndRenderer(app_title,
                                     vhw_display_w() * ZOOM + 8,
                                     vhw_display_h() * ZOOM + 8,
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
                                          vhw_display_w(),
                                          vhw_display_h(),
                                          SCALING)) {
        return SDL_APP_FAILURE;
    }

    SDL_SetRenderVSync(renderer, 1);

    if (!SDL_SetHint(SDL_HINT_MAIN_CALLBACK_RATE, FPS_CAP)) {
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE;
}


SDL_AppResult SDL_AppIterate(void* appstate) {
    SDL_ClearError();
    int ret = app_update();
    if (ret != SDL_APP_CONTINUE) {
        return ret;
    }

    // Render the virtual display to the actual screen
    if (!ensure_texture(vhw_display_w(), vhw_display_h())) {
        return SDL_APP_FAILURE;
    }
    vhw_display_render();
    vhw_display_update_texture(texture);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);
    return SDL_APP_CONTINUE;
}


SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
    vhw_input_enqueue_event(event);

    switch (event->type) {
        case SDL_EVENT_QUIT: return SDL_APP_SUCCESS;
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
    if (called_app_init) {
        app_exit();
    }
    vhw_input_free();
    vhw_display_free();
}