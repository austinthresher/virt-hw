#include "input.h"

#include <stddef.h>
#include <assert.h>

#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>

#ifndef VHW_INPUT_MAX_EVENTS
#define VHW_INPUT_MAX_EVENTS 256
#endif

static SDL_Event event_queue[VHW_INPUT_MAX_EVENTS];
static unsigned head = 0;
static unsigned tail = 0;
static unsigned count = 0;
static uint64_t stale_after_ns = 0;

static SDL_InitState init;
static SDL_Mutex *mut = NULL;

void vhw_input_init() {
    if (!SDL_ShouldInit(&init)) {
        return;
    }
    mut = SDL_CreateMutex();
    head = tail = count = 0;
    SDL_SetInitialized(&init, true);
}

void vhw_input_free() {
    if (!SDL_ShouldQuit(&init)) {
        return;
    }
    if (mut) {
        SDL_DestroyMutex(mut);
        mut = NULL;
    }
    SDL_SetInitialized(&init, false);
}

void vhw_input_stale_after(unsigned ms) {
    stale_after_ns = SDL_MS_TO_NS(ms);
}

static void drop_event() {
    // Prevent infinite recursion in vhw_input_dequeue_event
    uint64_t prev_stale_after = stale_after_ns;
    stale_after_ns = 0;
    SDL_Event tmp;
    vhw_input_dequeue_event(&tmp);
    stale_after_ns = prev_stale_after;
}

void vhw_input_enqueue_event(const SDL_Event *event) {
    assert(mut != NULL);
    switch (event->type) {
        // Explicitly ignore these events because they contain string pointers
        // that we won't handle correctly yet. This serves as a reminder until
        // we cache the strings ourselves (at least for TextEditing events).
        case SDL_EVENT_TEXT_EDITING:
        case SDL_EVENT_TEXT_EDITING_CANDIDATES:
        case SDL_EVENT_DROP_BEGIN:
        case SDL_EVENT_DROP_FILE:
        case SDL_EVENT_DROP_TEXT:
        case SDL_EVENT_DROP_COMPLETE:
        case SDL_EVENT_DROP_POSITION:
        case SDL_EVENT_CLIPBOARD_UPDATE:
            return; // Ignore the event
        
        // Input event whitelist
        case SDL_EVENT_QUIT: // We need to be able to exit
        case SDL_EVENT_KEY_DOWN:
        case SDL_EVENT_KEY_UP:
        case SDL_EVENT_KEYMAP_CHANGED:
        case SDL_EVENT_KEYBOARD_ADDED:
        case SDL_EVENT_KEYBOARD_REMOVED:
        case SDL_EVENT_SCREEN_KEYBOARD_SHOWN:
        case SDL_EVENT_SCREEN_KEYBOARD_HIDDEN:
        case SDL_EVENT_MOUSE_MOTION:
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP:
        case SDL_EVENT_MOUSE_WHEEL:
        case SDL_EVENT_MOUSE_ADDED:
        case SDL_EVENT_MOUSE_REMOVED:
        case SDL_EVENT_JOYSTICK_AXIS_MOTION:
        case SDL_EVENT_JOYSTICK_BALL_MOTION:
        case SDL_EVENT_JOYSTICK_HAT_MOTION:
        case SDL_EVENT_JOYSTICK_BUTTON_DOWN:
        case SDL_EVENT_JOYSTICK_BUTTON_UP:
        case SDL_EVENT_JOYSTICK_ADDED:
        case SDL_EVENT_JOYSTICK_REMOVED:
        case SDL_EVENT_JOYSTICK_BATTERY_UPDATED:
        case SDL_EVENT_JOYSTICK_UPDATE_COMPLETE:
        case SDL_EVENT_GAMEPAD_AXIS_MOTION:
        case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
        case SDL_EVENT_GAMEPAD_BUTTON_UP:
        case SDL_EVENT_GAMEPAD_ADDED:
        case SDL_EVENT_GAMEPAD_REMOVED:
        case SDL_EVENT_GAMEPAD_REMAPPED:
        case SDL_EVENT_GAMEPAD_TOUCHPAD_DOWN:
        case SDL_EVENT_GAMEPAD_TOUCHPAD_MOTION:
        case SDL_EVENT_GAMEPAD_TOUCHPAD_UP:
        case SDL_EVENT_GAMEPAD_SENSOR_UPDATE:
        case SDL_EVENT_GAMEPAD_UPDATE_COMPLETE:
        case SDL_EVENT_GAMEPAD_STEAM_HANDLE_UPDATED:
        case SDL_EVENT_FINGER_DOWN:
        case SDL_EVENT_FINGER_UP:
        case SDL_EVENT_FINGER_MOTION:
        case SDL_EVENT_FINGER_CANCELED:
        case SDL_EVENT_PINCH_BEGIN:
        case SDL_EVENT_PINCH_UPDATE:
        case SDL_EVENT_PINCH_END:
        case SDL_EVENT_SENSOR_UPDATE:
        case SDL_EVENT_PEN_PROXIMITY_IN:
        case SDL_EVENT_PEN_PROXIMITY_OUT:
        case SDL_EVENT_PEN_DOWN:
        case SDL_EVENT_PEN_UP:
        case SDL_EVENT_PEN_BUTTON_DOWN:
        case SDL_EVENT_PEN_BUTTON_UP:
        case SDL_EVENT_PEN_MOTION:
        case SDL_EVENT_PEN_AXIS:
            break; // Continue below
        
        default:
            // Pass user events through
            if (event->type >= SDL_EVENT_USER) break;
            return; // Something else, ignore it
    }
    // We're keeping the event, put it in the queue
    SDL_LockMutex(mut);
    while (vhw_input_full()) { // Drop the oldest event
        drop_event();
    }
    event_queue[head] = *event;
    head = (head + 1) % VHW_INPUT_MAX_EVENTS;
    count++;
    SDL_UnlockMutex(mut);
}

bool vhw_input_dequeue_event(SDL_Event *event) {
    assert(mut != NULL);
    SDL_LockMutex(mut);
    uint64_t age;
retry:
    if (count == 0) {
        SDL_UnlockMutex(mut);
        return false;
    }
    age = SDL_GetTicksNS() - event_queue[tail].common.timestamp;
    if (stale_after_ns && age >= stale_after_ns) {
        drop_event();
        goto retry;
    }
    *event = event_queue[tail];
    tail = (tail + 1) % VHW_INPUT_MAX_EVENTS;
    count--;
    SDL_UnlockMutex(mut);
    return true;
}

void vhw_input_flush_events() {
    assert(mut != NULL);
    SDL_LockMutex(mut);
    head = tail = count = 0;
    SDL_UnlockMutex(mut);
}

unsigned vhw_input_max_events() {
    return VHW_INPUT_MAX_EVENTS;
}

unsigned vhw_input_num_events() {
    return count;
}

bool vhw_input_full() {
    assert(mut != NULL);
    SDL_LockMutex(mut);
    bool ret = count >= VHW_INPUT_MAX_EVENTS;
    SDL_UnlockMutex(mut);
    return ret;
}