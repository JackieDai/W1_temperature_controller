CC ?= cc
CPPFLAGS := -Iinclude
CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror
BUILD_DIR := build

CONTROLLER_SRC := src/temp_controller.c
DEMO_SRC := src/main.c
TEST_SRC := tests/test_temp_controller.c
DEMO := $(BUILD_DIR)/controller_demo
TEST := $(BUILD_DIR)/test_temp_controller

.PHONY: all run test debug sanitize clean

all: $(DEMO) $(TEST)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(DEMO): $(CONTROLLER_SRC) $(DEMO_SRC) include/temp_controller.h | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(CONTROLLER_SRC) $(DEMO_SRC) -o $@

$(TEST): $(CONTROLLER_SRC) $(TEST_SRC) include/temp_controller.h | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(CONTROLLER_SRC) $(TEST_SRC) -o $@

run: $(DEMO)
	./$(DEMO)

test: $(TEST)
	./$(TEST)

debug: CFLAGS += -O0 -g3
debug: clean all
	mkdir -p $(BUILD_DIR)/debug
	cp $(DEMO) $(BUILD_DIR)/debug/controller_demo

sanitize: CFLAGS += -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer
sanitize: clean $(TEST)
	./$(TEST)

clean:
	rm -rf $(BUILD_DIR)
