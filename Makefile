CC     := gcc
CFLAGS += $(shell pkg-config --cflags sdl3) -Wall -O3
LDLIBS += $(shell pkg-config --libs sdl3)
LIBSRC := $(wildcard vhw/*.c)
LIBINC := $(wildcard vhw/*.h)
LIBOBJ := $(LIBSRC:.c=.o)

SRC    := main.c

all: mixed-demo text-demo ifb-demo vdp-demo

vhw/%.o: vhw/%.c $(LIBINC)
	$(CC) $(CFLAGS) -c $< -o $@ $(LDLIBS)

mixed-demo: mixed_demo.c $(SRC) $(LIBOBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

text-demo: text_demo.c $(SRC) $(LIBOBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

ifb-demo: ifb_demo.c $(SRC) $(LIBOBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

vdp-demo: vdp_demo.c $(SRC) $(LIBOBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

clean:
	rm -f mixed-demo text-demo ifb-demo vdp-demo $(LIBOBJ)

.PHONY: all clean
