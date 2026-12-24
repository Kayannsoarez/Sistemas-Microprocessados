# Compila o lab: mingw32-make (Windows) ou make (Linux)
# Precisa do gcc no PATH

BUILD = build
CC = gcc
CFLAGS = -std=c99 -O2 -Wall -Wextra

all: $(BUILD)/decoder

$(BUILD)/decoder: decoder.c | $(BUILD)
	$(CC) $(CFLAGS) $< -o $@

$(BUILD):
	mkdir $(BUILD)

.PHONY: all
