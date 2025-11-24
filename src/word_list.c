/*
 * Project: Word Guessing Game in C
 * File: word_list.c
 * Author: Mobin Yousefi
 * GitHub: https://github.com/mobinyousefi-cs
 * License: MIT
 *
 * Description:
 *   Implementation of the built-in word dictionary and random
 *   selection utilities.
 */

#include "word_list.h"

#include <stdlib.h>

/*
 * A small, representative dictionary. You can freely extend this list.
 */
const char *const WORD_LIST[] = {
    "computer",
    "science",
    "algorithm",
    "network",
    "database",
    "hardware",
    "software",
    "compiler",
    "optimization",
    "parallel",
    "analysis",
    "structure",
    "function",
    "variable",
    "pointer",
    "integer",
    "library",
    "program",
    "system",
    "process"
};

const size_t WORD_LIST_SIZE = sizeof(WORD_LIST) / sizeof(WORD_LIST[0]);

const char *word_list_get_random(void)
{
    if (WORD_LIST_SIZE == 0U)
    {
        return NULL;
    }

    size_t index = (size_t)(rand() % (int)WORD_LIST_SIZE);
    return WORD_LIST[index];
}
