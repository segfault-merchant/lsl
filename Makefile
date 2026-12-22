
# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 \
         -D_POSIX_C_SOURCE=200809L \
         -Iinclude -Itest -Itest/munit

LDFLAGS =

# Project configuration
BUILD_DIR = build
TARGET = $(BUILD_DIR)/program
TEST_TARGET = $(BUILD_DIR)/test_runner

SRC_DIR = src
TEST_DIR = test
MUNIT_DIR = $(TEST_DIR)/munit

# Application sources
SRC = $(wildcard $(SRC_DIR)/*.c)
LIB_SRC = $(filter-out $(SRC_DIR)/main.c,$(SRC))

# Test sources (excluding Munit implementation)
TEST_SRC = $(filter-out $(TEST_DIR)/main.c,$(wildcard $(TEST_DIR)/*.c))

MUNIT_SRC = $(MUNIT_DIR)/munit.c
TEST_MAIN = $(TEST_DIR)/main.c

# Object files
OBJ = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRC))

.PHONY: all clean test

all: $(TARGET)

$(BUILD_DIR):
	mkdir -p $@

# Application
$(TARGET): $(OBJ) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Tests
test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(TEST_MAIN) $(TEST_SRC) $(MUNIT_SRC) $(LIB_SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	rm -rf $(BUILD_DIR)
