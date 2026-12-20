#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "vhw/display.h"
#include "vhw/input.h"

#include <stdbool.h>

#define FPS_CAP "60"
#define SCALING SDL_LOGICAL_PRESENTATION_INTEGER_SCALE
#define ZOOM 2

// These linked separately so that this file can focus entirely on SDL
bool app_init();
SDL_AppResult app_update();
void app_exit();
extern const char *app_title;

static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static SDL_Texture *texture = NULL;
static bool called_app_init = false;
static SDL_AtomicInt running;
static SDL_Thread *thread = NULL;

int SDLCALL app_thread(void *_ctx) {
    while (SDL_GetAtomicInt(&running)) {
        SDL_ClearError();
        int ret = app_update();
        if (ret != SDL_APP_CONTINUE) {
            SDL_SetAtomicInt(&running, 0);
            return ret;
        }
    }
    return SDL_APP_SUCCESS;
}

static void quit() {
    if (SDL_SetAtomicInt(&running, 0)) {
        // Make sure we aren't waiting forever on the display
        vhw_display_notify(UINT64_MAX);
    }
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

    SDL_SetAtomicInt(&running, 1);
    thread = SDL_CreateThread(app_thread, app_title, NULL);

    if (thread == NULL) {
        quit();
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appstate) {
    if (!SDL_GetAtomicInt(&running)) {
        return SDL_APP_SUCCESS;
    }

    if (texture && (texture->w != vhw_display_w() ||
                    texture->h == vhw_display_h())) {
        SDL_DestroyTexture(texture);
        texture = NULL;
    }
    if (!texture) {
        texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888,
            SDL_TEXTUREACCESS_STREAMING, vhw_display_w(), vhw_display_h());
        SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
    }

    // Render the virtual display to the actual screen
    uint64_t frame = vhw_display_update_texture(texture);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, texture, NULL, NULL);
    SDL_RenderPresent(renderer);
    vhw_display_notify(frame);
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
    vhw_input_enqueue_event(event);

    switch (event->type) {
        case SDL_EVENT_QUIT:
            quit();
            return SDL_APP_SUCCESS;
        case SDL_EVENT_KEY_DOWN:
            if (event->key.key == SDLK_ESCAPE) {
                quit();
                return SDL_APP_SUCCESS;
            }
            break;
    }
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* appstate, SDL_AppResult result) {
    quit(); // Just in case
    if (thread) {
        int ret;
        SDL_WaitThread(thread, &ret);
        if (result == SDL_APP_SUCCESS) {
            result = ret;
        }
    }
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