/*
 * Project: Word Guessing Game in C
 * File: word_list.h
 * Author: Mobin Yousefi
 * GitHub: https://github.com/mobinyousefi-cs
 * License: MIT
 *
 * Description:
 *   Public API for accessing the built-in word dictionary used by
 *   the Word Guessing Game.
 */

#ifndef WORD_LIST_H
#define WORD_LIST_H

#include <stddef.h>

/*
 * Exposed read-only dictionary and its size. The underlying storage
 * is defined in word_list.c.
 */
extern const char *const WORD_LIST[];
extern const size_t WORD_LIST_SIZE;

/*
 * Return a random word from the dictionary, or NULL if the dictionary
 * is empty.
 */
const char *word_list_get_random(void);

#endif /* WORD_LIST_H */
