#include <stdio.h>
#include "stats.h"

#define STATS_FILE "stats.txt"

void load_stats(Stats *stats) {
    FILE *file = fopen(STATS_FILE, "r");

    if (file == NULL) {
        stats->total_games = 0;
        stats->wins = 0;
        stats->losses = 0;
        stats->easy_games = 0;
        stats->medium_games = 0;
        stats->hard_games = 0;
        stats->best_attempts = 0;
        return;
    }

    if (fscanf(file, "%d %d %d %d %d %d %d", &stats->total_games, &stats->wins, &stats->losses, &stats->easy_games, &stats->medium_games, &stats->hard_games, &stats->best_attempts) != 7) {
        stats->total_games = 0;
        stats->wins = 0;
        stats->losses = 0;
        stats->easy_games = 0;
        stats->medium_games = 0;
        stats->hard_games = 0;
        stats->best_attempts = 0;
    }

    fclose(file);
}

void save_stats(const Stats *stats) {
    FILE *file = fopen(STATS_FILE, "w");

    if (file == NULL) {
        printf("Could not save statistics :(");
        return;
    }

    fprintf(file, "%d %d %d %d %d %d %d", stats->total_games, stats->wins, stats->losses, stats->easy_games, stats->medium_games, stats->hard_games, stats->best_attempts);
    fclose(file);
}

void record_game(Stats *stats, int difficulty, int result, int attempts) {
    stats->total_games++;

    if (result == 1) {
        stats->wins++;

        if (stats->best_attempts == 0 || attempts < stats->best_attempts) {
            stats->best_attempts = attempts;
        }
    }
    else {
        stats->losses++;
    }

    if (difficulty == 1) {
        stats->easy_games++;
    }
    else if (difficulty == 2) {
        stats->medium_games++;
    }
    else if (difficulty == 3) {
        stats->hard_games++;
    }

    save_stats(stats);
}

void display_stats(const Stats *stats) {
    float win_rate = 0;

    if (stats->total_games > 0) {
        win_rate = (float)stats->wins / stats->total_games * 100;
    }

    printf("\n========== Statistics ==========\n");
    printf("\nGames played:               %d\n", stats->total_games);
    printf("Wins:                       %d\n", stats->wins);
    printf("Losses:                     %d\n", stats->losses);
    printf("Win rate:                 %.1f%%\n", win_rate);
    printf("\nGames by difficulty:\n");
    printf("Easy:                       %d\n", stats->easy_games);
    printf("Medium:                     %d\n", stats->medium_games);
    printf("Hard:                       %d\n", stats->hard_games);

    if (stats->best_attempts > 0) {
        printf("\nBest win:             %d attempt(s)\n", stats->best_attempts);
    }
    else {
        printf("\nBest win: none yet :(\n");
    }
    
    printf("\n================================\n");
}