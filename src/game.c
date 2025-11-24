/*
 * Project: Word Guessing Game in C
 * File: game.c
 * Author: Mobin Yousefi
 * GitHub: https://github.com/mobinyousefi-cs
 * License: MIT
 *
 * Description:
 *   Implementation of core game logic: initialization, processing of
 *   guesses, and reporting of the current game state.
 */

#include "game.h"

#include <stdio.h>
#include <string.h>
#include <ctype.h>

static size_t safe_strlen(const char *s)
{
    return (s == NULL) ? 0U : strlen(s);
}

static void normalize_to_lower(char *s)
{
    if (s == NULL)
    {
        return;
    }

    for (; *s != '\0'; ++s)
    {
        *s = (char)tolower((unsigned char)*s);
    }
}

bool game_is_valid_letter(char c)
{
    return isalpha((unsigned char)c) != 0;
}

static char normalize_letter(char c)
{
    return (char)tolower((unsigned char)c);
}

bool game_has_been_tried(const GameState *state, char letter)
{
    if (state == NULL)
    {
        return false;
    }

    letter = normalize_letter(letter);

    for (size_t i = 0; i < state->used_count; ++i)
    {
        if (state->used_letters[i] == letter)
        {
            return true;
        }
    }
    return false;
}

bool game_init(GameState *state, const char *word)
{
    if (state == NULL || word == NULL)
    {
        return false;
    }

    size_t len = safe_strlen(word);
    if (len == 0U || len >= MAX_WORD_LENGTH)
    {
        return false;
    }

    state->secret_word = word;
    state->remaining_attempts = MAX_WRONG_ATTEMPTS;
    state->used_count = 0U;
    state->game_over = false;
    state->won = false;

    /* Initialize masked word and used letters */
    for (size_t i = 0; i < len; ++i)
    {
        char c = word[i];
        if (isalpha((unsigned char)c))
        {
            state->masked_word[i] = '_';
        }
        else
        {
            /* Preserve non-letter characters such as hyphens or spaces */
            state->masked_word[i] = c;
        }
    }
    state->masked_word[len] = '\0';

    for (size_t i = 0; i < sizeof(state->used_letters); ++i)
    {
        state->used_letters[i] = '\0';
    }

    return true;
}

static void update_win_condition(GameState *state)
{
    if (state == NULL)
    {
        return;
    }

    /* Player wins if there are no underscores left in masked_word */
    if (strchr(state->masked_word, '_') == NULL)
    {
        state->game_over = true;
        state->won = true;
    }
    else if (state->remaining_attempts <= 0)
    {
        state->game_over = true;
        state->won = false;
    }
}

static void register_used_letter(GameState *state, char letter)
{
    if (state == NULL || state->used_count >= sizeof(state->used_letters))
    {
        return;
    }

    letter = normalize_letter(letter);
    state->used_letters[state->used_count++] = letter;
}

bool game_guess_letter(GameState *state, char letter)
{
    if (state == NULL)
    {
        return false;
    }

    if (!game_is_valid_letter(letter) || state->game_over)
    {
        return false;
    }

    letter = normalize_letter(letter);
    register_used_letter(state, letter);

    const char *word = state->secret_word;
    size_t len = safe_strlen(word);

    int hit = 0;
    for (size_t i = 0; i < len; ++i)
    {
        char c = (char)tolower((unsigned char)word[i]);
        if (c == letter && state->masked_word[i] == '_')
        {
            state->masked_word[i] = word[i];
            hit = 1;
        }
    }

    if (!hit)
    {
        state->remaining_attempts--;
    }

    update_win_condition(state);
    return hit != 0;
}

bool game_guess_word(GameState *state, const char *guess)
{
    if (state == NULL || guess == NULL)
    {
        return false;
    }

    if (state->game_over)
    {
        return false;
    }

    char buffer_secret[MAX_WORD_LENGTH];
    char buffer_guess[MAX_WORD_LENGTH];

    size_t len_secret = safe_strlen(state->secret_word);
    size_t len_guess = safe_strlen(guess);

    if (len_secret == 0U || len_secret >= MAX_WORD_LENGTH ||
        len_guess == 0U || len_guess >= MAX_WORD_LENGTH)
    {
        return false;
    }

    strncpy(buffer_secret, state->secret_word, MAX_WORD_LENGTH - 1U);
    buffer_secret[MAX_WORD_LENGTH - 1U] = '\0';

    strncpy(buffer_guess, guess, MAX_WORD_LENGTH - 1U);
    buffer_guess[MAX_WORD_LENGTH - 1U] = '\0';

    normalize_to_lower(buffer_secret);
    normalize_to_lower(buffer_guess);

    if (strcmp(buffer_secret, buffer_guess) == 0)
    {
        /* Correct full-word guess: reveal the entire word */
        strncpy(state->masked_word, state->secret_word, MAX_WORD_LENGTH - 1U);
        state->masked_word[MAX_WORD_LENGTH - 1U] = '\0';

        state->game_over = true;
        state->won = true;
        return true;
    }

    /* Wrong word guess costs an attempt */
    state->remaining_attempts--;
    update_win_condition(state);
    return false;
}

void game_print_state(const GameState *state)
{
    if (state == NULL)
    {
        return;
    }

    printf("Current word: %s\n", state->masked_word);
    printf("Remaining wrong attempts: %d\n", state->remaining_attempts);

    printf("Used letters: ");
    if (state->used_count == 0U)
    {
        printf("(none)");
    }
    else
    {
        for (size_t i = 0; i < state->used_count; ++i)
        {
            printf("%c", state->used_letters[i]);
            if (i + 1U < state->used_count)
            {
                printf(", ");
            }
        }
    }
    printf("\n\n");
}
