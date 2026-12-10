CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -std=c11
CPPFLAGS = -I../include

BUILD_DIR = ../build/tests

# Every systems/test_*.c becomes its own binary. Main is excluded from the
# library sources because each test file provides its own entry point.
TEST_SRC = $(wildcard systems/test_*.c)
TEST_BINS = $(patsubst systems/%.c,$(BUILD_DIR)/%,$(TEST_SRC))
LIB_SRC = $(shell find ../src -name '*.c' ! -name 'main.c')
HEADERS = $(shell find ../include -name '*.h')

all: $(TEST_BINS)

$(BUILD_DIR)/%: systems/%.c $(LIB_SRC) $(HEADERS)
	mkdir -p $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LIB_SRC) -o $@

run: all
	@set -e; for t in $(TEST_BINS); do echo "== $$t =="; ./$$t; done

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all run clean
