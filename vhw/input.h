// This is less a virtual piece of hardware and more a wrapper around SDL input
// events. Still, this would likely be necessary for any kind of input device,
// so I've included it. Specifically, this provides a means for input to be
// consumed at-will and on another thread without delaying the "real" SDL event
// loop.

// Not all SDL events are forwarded; for now, we only look at a few types.
// TODO: Make sure MouseMotionEvents don't overflow the input buffer

// StartTextInput/EndTextInput and associated events are ignored until I
// actually need them, since they'll probably make this more complicated.
// Be careful with any events that contain pointers (like TextInputEvent) that
// might point to internal SDL buffers, since they've almost certainly been 
// clobbered by the time anything would read the event from here. We'll need to
// special-case any events with string pointers and copy the string until the
// event has been consumed.

#ifndef VHW_INPUT_H_
#define VHW_INPUT_H_

#include <stdbool.h>

typedef union SDL_Event SDL_Event;

void vhw_input_init();
void vhw_input_free();

// When this is nonzero, vhw_input_dequeue_event will skip older events.
void vhw_input_stale_after(unsigned ms);

// These are thread-safe. See input.c for what gets ignored.
void vhw_input_enqueue_event(const SDL_Event *event);
bool vhw_input_dequeue_event(SDL_Event *event);
void vhw_input_flush_events();

unsigned vhw_input_max_events();
unsigned vhw_input_num_events();
bool vhw_input_full();


#endif