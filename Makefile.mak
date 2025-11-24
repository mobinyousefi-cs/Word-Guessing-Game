# Project: Word Guessing Game in C
# Author: Mobin Yousefi
# GitHub: https://github.com/mobinyousefi-cs
# License: MIT

CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Wpedantic -O2
TARGET  := word_guess

SRC_DIR := src
OBJ_DIR := build

SOURCES := $(SRC_DIR)/main.c \
           $(SRC_DIR)/game.c \
           $(SRC_DIR)/word_list.c \
           $(SRC_DIR)/io_utils.c

OBJECTS := $(OBJ_DIR)/main.o \
           $(OBJ_DIR)/game.o \
           $(OBJ_DIR)/word_list.o \
           $(OBJ_DIR)/io_utils.o

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) -r $(OBJ_DIR) $(TARGET)
