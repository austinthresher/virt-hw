CC         := gcc
CFLAGS     := -Wall
TARGET     := demo
LIBSRCS    := vhw/ram.c vhw/display.c vhw/ifb.c vhw/font.c vhw/text.c
LIBINCS    := vhw/ram.h vhw/display.h vhw/ifb.h vhw/font.h vhw/text.h vhw/types.h
LIBOBJS    := $(LIBSRCS:.c=.o)
SRCS       := main.c
SDL3_FLAGS := $(shell pkg-config --cflags sdl3)
SDL3_LIBS  := $(shell pkg-config --libs sdl3)
CFLAGS += -O3 $(SDL3_FLAGS)
LDLIBS += $(SDL3_LIBS)

all: $(TARGET)

vhw/%.o: vhw/%.c $(LIBINCS)
	$(CC) $(CFLAGS) -c $< -o $@ $(LDLIBS)

$(TARGET): $(SRCS) $(LIBOBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

debug: CFLAGS += -g -DDEBUG -O0
debug: $(SRCS) $(LIBOBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

clean:
	rm -f $(TARGET) *.o vhw/*.o

.PHONY: all clean
