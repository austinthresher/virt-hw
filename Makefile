CC         := gcc
CFLAGS     := -Wall
TARGET     := demo
SRCS       := main.c ram.c display.c indexedfb.c font.c text.c
INCS       := ram.h display.h indexedfb.h font.h text.h
SDL3_FLAGS := $(shell pkg-config --cflags sdl3)
SDL3_LIBS  := $(shell pkg-config --libs sdl3)

all: $(TARGET)

$(TARGET): CFLAGS += -O3 $(SDL3_FLAGS)
$(TARGET): LDLIBS += $(SDL3_LIBS)
$(TARGET): $(SRCS) $(INCS)
	$(CC) $(CFLAGS) $(SRCS) -o $@ $(LDLIBS)

debug: CFLAGS += -g -DDEBUG -O0 $(SDL3_FLAGS)
debug: LDLIBS += $(SDL3_LIBS)
debug: $(SRCS) $(INCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LDLIBS)

clean:
	rm -f $(TARGET)

.PHONY: all clean
