#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"

int play_game(int max_num, int attempts) {
    int secret = (rand() % max_num) + 1;

    int guess;
    int irtn;
    int ch;

    for (int i = 0; i < attempts; i++) {
        irtn = 0;
        while (irtn != 1) {
            printf("Guess the number (%d/%d): ", i + 1, attempts);
            fflush(stdout);
            irtn = scanf("%d", &guess);

            if (irtn != 1) {
                if (irtn == EOF) {
                    return -1;
                }

                while ((ch = getchar()) != '\n' && ch != EOF) {   
                }
            }
            else {
                if (guess < 1 || guess > max_num) {
                    printf("Invalid guess! Enter a number between 1 and %d.\n", max_num);
                    irtn = 0;
                }
                else {
                    break;
                }
            }
        }

        if (guess > secret) {
            printf("Lower!\n");
        }
        else if (guess < secret) {
            printf("Higher!\n");
        }
        else {
            printf("You Won! :)\n");
            return 1;
        }
    }

    printf("You Lost :(\n");
    printf("The number was %d.\n", secret);

    return 0;
}