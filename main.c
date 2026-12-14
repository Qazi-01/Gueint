#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"
#include "stats.h"

int main(void) {
    printf("__________________________________\n");
    printf("\n");
    printf("              GUEINT\n");
    printf("__________________________________\n");
    printf("\n");

    int difficulty;
    int max_num;
    int attempts;
    int used_attempts;
    int play_again = 1;
    int result;

    Stats *stats;
    load_stats(&stats);
    srand(time(NULL));

    while (play_again == 1) {
        printf("Difficulties:\n");
        printf(" Easy       (1-50,  7 attempts)\n");
        printf(" Medium     (1-75,  5 attempts)\n");
        printf(" Hard       (1-100, 3 attempts)\n");
        printf("Select (1-3): ");
        
        if (scanf("%d", &difficulty) != 1) {
            printf("Invalid input :(\n");
            return 1;
        }

        printf("");

        if (difficulty == 1) {
            max_num = 50;
            attempts = 7;
        }
        else if (difficulty == 2) {
            max_num = 75;
            attempts = 5;
        }
        else if (difficulty == 3) {
            max_num = 100;
            attempts = 3;
        }
        else {
            printf("Invalid difficulty selection :(\n");
            return -1;
        }

        result = play_game(max_num, attempts, &used_attempts);

        if (result == -1) {
            printf("\nGame interrupted :(\n");
            return 1;
        }

        record_game(&stats, difficulty, result, used_attempts);

        printf("Play again? (1 = Yes, 0 = Exit): ");
        if (scanf("%d", &play_again) != 1) {
            printf("Invalid input. Exiting game...\n");
            return 1;
        }

        if (play_again != 0 && play_again != 1) {
            printf("Invalid choice. Exiting game...\n");
            return 1;
        }
    }

    display_stats(&stats);
    printf("\nThanks for playing GUEINT!\n");
    return 0;
}