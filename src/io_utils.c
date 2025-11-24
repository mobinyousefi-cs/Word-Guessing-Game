/*
 * Project: Word Guessing Game in C
 * File: io_utils.c
 * Author: Mobin Yousefi
 * GitHub: https://github.com/mobinyousefi-cs
 * License: MIT
 *
 * Description:
 *   Implementation of various input and output helpers used by the
 *   Word Guessing Game.
 */

#include "io_utils.h"

#include <stdio.h>
#include <ctype.h>
#include <string.h>

bool io_read_line(char *buffer, size_t size)
{
    if (buffer == NULL || size == 0U)
    {
        return false;
    }

    if (fgets(buffer, (int)size, stdin) == NULL)
    {
        return false; /* EOF or error */
    }

    /* Strip trailing newline if present */
    size_t len = strlen(buffer);
    if (len > 0U && buffer[len - 1U] == '\n')
    {
        buffer[len - 1U] = '\0';
    }

    return true;
}

char io_read_letter(void)
{
    char buffer[32];
    if (!io_read_line(buffer, sizeof(buffer)))
    {
        return '\0';
    }

    for (size_t i = 0; buffer[i] != '\0'; ++i)
    {
        unsigned char c = (unsigned char)buffer[i];
        if (!isspace(c))
        {
            return (char)tolower(c);
        }
    }

    return '\0'; /* No non-whitespace character found */
}

void io_print_welcome(void)
{
    printf("====================================\n");
    printf("      W O R D   G U E S S E R       \n");
    printf("====================================\n");
    printf("A simple word guessing game in C.\n");
    printf("Try to reveal the hidden word before\n");
    printf("you run out of attempts.\n\n");
}

void io_print_instructions(void)
{
    printf("================ INSTRUCTIONS ================\n");
    printf("1. The game chooses a random hidden word.\n");
    printf("2. The word is displayed as underscores.\n");
    printf("3. On each turn, you can:\n");
    printf("   - Guess a single letter.\n");
    printf("   - Guess the entire word at once.\n");
    printf("4. Correct letter guesses reveal all matching\n");
    printf("   positions in the word.\n");
    printf("5. Incorrect guesses reduce your remaining\n");
    printf("   attempts. If attempts reach zero, you lose.\n");
    printf("6. The game is not case-sensitive: 'A' and 'a'\n");
    printf("   are treated the same.\n");
    printf("=============================================\n\n");
}
