
CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -Iinclude -std=c11

SRC = $(shell find src -name '*.c')
HEADERS = $(shell find include -name '*.h')

BUILD_DIR = build
TARGET = $(BUILD_DIR)/the-last-ashes

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all run clean
