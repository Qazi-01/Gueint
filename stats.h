#ifndef STATS_H
#define STATS_H

typedef struct {
    int total_games;
    int wins;
    int losses;

    int easy_games;
    int medium_games;
    int hard_games;

    int best_attempts;
} Stats;

void load_stats(Stats *stats);
void save_stats(const Stats *stats);
void record_game(Stats *stats, int difficulty, int result, int attempts);
void display_stats(const Stats *stats);

#endif