# ==========================================================
#  Project:    Employee Database Management with File System
#  File:       Makefile
#  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
#  Created:    2025-12-06
#  Updated:    2025-12-06
#  License:    MIT License (see LICENSE file for details)
# ==========================================================
#
#  Description:
#      Build configuration for the Employee Database Management
#      project using a simple GCC-based workflow.
#
#  Usage:
#      make          # build the main executable
#      make clean    # remove build artifacts
#
#  Notes:
#      - Requires a C11-compatible compiler (e.g., gcc or clang).
#      - Object files are placed in the build/ directory.
#
# ==========================================================

CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -O2 -Iinclude
LDFLAGS :=

SRC_DIR := src
OBJ_DIR := build
BIN     := employee_db

SRCS := \
	$(SRC_DIR)/main.c \
	$(SRC_DIR)/employee.c \
	$(SRC_DIR)/db.c \
	$(SRC_DIR)/menu.c \
	$(SRC_DIR)/utils.c

OBJS := $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

.PHONY: all clean dirs

all: dirs $(BIN)

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

dirs:
	@mkdir -p $(OBJ_DIR)

clean:
	$(RM) -r $(OBJ_DIR) $(BIN)
