CC = gcc
CFLAGS = -Wall -Werror -Wextra $(shell pkg-config --cflags sdl3)
LIBS = $(shell pkg-config --libs sdl3) -lm

PREFIX ?= /usr/local
BINDIR = $(PREFIX)/bin

OUT_DIR = out
TARGET = $(OUT_DIR)/ws
SRCS = ws.c
OBJS = $(addprefix $(OUT_DIR)/, $(SRCS:.c=.o))

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) $(LIBS)

$(OUT_DIR)/%.o: %.c | $(OUT_DIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT_DIR):
	mkdir -p $(OUT_DIR)

run: $(TARGET)
	./$(TARGET)

install: $(TARGET)
	mkdir -p $(DESTDIR)$(BINDIR)
	cp -p $(TARGET) $(DESTDIR)$(BINDIR)

uninstall:
	rm -f $(DESTDIR)$(BINDIR)/ws

clean:
	rm -rf $(OUT_DIR)

.PHONY: all run install uninstall clean
