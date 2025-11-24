/*
 * Project: Word Guessing Game in C
 * File: main.c
 * Author: Mobin Yousefi
 * GitHub: https://github.com/mobinyousefi-cs
 * License: MIT
 *
 * Description:
 *   Entry point of the Word Guessing Game. Provides the main menu,
 *   handles the high-level game loop, and orchestrates interactions
 *   between the game logic and I/O utilities.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game.h"
#include "word_list.h"
#include "io_utils.h"

static void run_game_session(void);
static int show_main_menu_and_get_choice(void);

int main(void)
{
    /* Seed the PRNG once for the entire program */
    srand((unsigned int)time(NULL));

    io_print_welcome();

    int choice;
    while ((choice = show_main_menu_and_get_choice()) != 0)
    {
        switch (choice)
        {
            case 1:
                run_game_session();
                break;
            case 2:
                io_print_instructions();
                break;
            default:
                printf("[!] Unknown option. Please try again.\n\n");
                break;
        }
    }

    printf("\nThanks for playing. Goodbye!\n");
    return 0;
}

static int show_main_menu_and_get_choice(void)
{
    char buffer[32];
    int option = -1;

    printf("============================\n");
    printf("  WORD GUESSING GAME - MENU\n");
    printf("============================\n");
    printf("[1] Start a new game\n");
    printf("[2] View instructions\n");
    printf("[0] Exit\n");
    printf("----------------------------\n");
    printf("Enter your choice: ");

    if (!io_read_line(buffer, sizeof(buffer)))
    {
        printf("\n[!] Input error detected. Exiting.\n");
        return 0;
    }

    if (sscanf(buffer, "%d", &option) != 1)
    {
        printf("[!] Invalid input. Please enter a number.\n\n");
        return -1;
    }

    printf("\n");
    return option;
}

static void run_game_session(void)
{
    GameState state;
    char again_buffer[16];

    do
    {
        const char *secret = word_list_get_random();
        if (secret == NULL)
        {
            printf("[!] Word list is empty. Cannot start a game.\n\n");
            return;
        }

        if (!game_init(&state, secret))
        {
            printf("[!] Failed to initialize game state.\n\n");
            return;
        }

        printf("A new word has been chosen. Good luck!\n\n");

        while (!state.game_over)
        {
            game_print_state(&state);

            printf("Choose an action:\n");
            printf("  (L) Guess a letter\n");
            printf("  (W) Guess the whole word\n");
            printf("  (Q) Quit this round\n");
            printf("Your choice: ");

            char action = io_read_letter();
            if (action == '\0')
            {
                printf("[!] Input error. Aborting round.\n\n");
                return;
            }

            switch (action)
            {
                case 'l':
                {
                    printf("Enter a letter: ");
                    char letter = io_read_letter();
                    if (letter == '\0')
                    {
                        printf("[!] Input error. Aborting round.\n\n");
                        return;
                    }

                    if (!game_is_valid_letter(letter))
                    {
                        printf("[!] Please enter an alphabetic letter (A-Z).\n\n");
                        break;
                    }

                    if (game_has_been_tried(&state, letter))
                    {
                        printf("[!] You already tried the letter '%c'. Try another one.\n\n", letter);
                        break;
                    }

                    int correct = game_guess_letter(&state, letter);
                    if (correct)
                    {
                        printf("[+] Good job! The letter '%c' is in the word.\n\n", letter);
                    }
                    else
                    {
                        printf("[-] Sorry, the letter '%c' is not in the word.\n\n", letter);
                    }
                    break;
                }
                case 'w':
                {
                    char guess_buffer[64];
                    printf("Enter your word guess: ");
                    if (!io_read_line(guess_buffer, sizeof(guess_buffer)))
                    {
                        printf("[!] Input error. Aborting round.\n\n");
                        return;
                    }

                    if (!game_guess_word(&state, guess_buffer))
                    {
                        printf("[-] That is not the correct word.\n\n");
                    }
                    else
                    {
                        printf("[+] Excellent! You guessed the word.\n\n");
                    }
                    break;
                }
                case 'q':
                    state.game_over = 1;
                    state.won = 0;
                    printf("You chose to quit this round.\n\n");
                    break;
                default:
                    printf("[!] Unknown action. Please choose L, W, or Q.\n\n");
                    break;
            }
        }

        if (state.won)
        {
            printf("============================\n");
            printf("  CONGRATULATIONS, YOU WON!\n");
            printf("  The word was: %s\n", state.secret_word);
            printf("============================\n\n");
        }
        else
        {
            printf("============================\n");
            printf("  GAME OVER\n");
            printf("  The word was: %s\n", state.secret_word);
            printf("============================\n\n");
        }

        printf("Play another round? (Y/N): ");
        if (!io_read_line(again_buffer, sizeof(again_buffer)))
        {
            printf("\n[!] Input error. Exiting.\n");
            return;
        }

    } while (again_buffer[0] == 'y' || again_buffer[0] == 'Y');

    printf("\nReturning to main menu...\n\n");
}
