CC     := gcc
CFLAGS += $(shell pkg-config --cflags sdl3) -Wall -O3
LDLIBS += $(shell pkg-config --libs sdl3)
LIBSRC := $(wildcard vhw/*.c)
LIBINC := $(wildcard vhw/*.h)
LIBOBJ := $(LIBSRC:.c=.o)

TARGET := demo
SRC    := main.c app.c

all: $(TARGET)

vhw/%.o: vhw/%.c $(LIBINC)
	$(CC) $(CFLAGS) -c $< -o $@ $(LDLIBS)

$(TARGET): $(SRC) $(LIBOBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

debug: CFLAGS += -g -DDEBUG -O0
debug: $(SRC) $(LIBOBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

clean:
	rm -f $(TARGET) $(LIBOBJ)

.PHONY: all clean
