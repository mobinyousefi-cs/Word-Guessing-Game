/*
 * Project: Word Guessing Game in C
 * File: io_utils.h
 * Author: Mobin Yousefi
 * GitHub: https://github.com/mobinyousefi-cs
 * License: MIT
 *
 * Description:
 *   Input/output helper utilities used across the Word Guessing Game.
 */

#ifndef IO_UTILS_H
#define IO_UTILS_H

#include <stddef.h>
#include <stdbool.h>

/*
 * Read a line from stdin into the provided buffer, stripping the
 * trailing newline (if present). Returns true on success, false on
 * EOF or error.
 */
bool io_read_line(char *buffer, size_t size);

/*
 * Read the first non-whitespace character from stdin and convert it
 * to lowercase. Returns '\0' on EOF or error.
 */
char io_read_letter(void);

/*
 * Print a welcome banner for the game.
 */
void io_print_welcome(void);

/*
 * Print detailed instructions explaining how to play the game.
 */
void io_print_instructions(void);

#endif /* IO_UTILS_H */
