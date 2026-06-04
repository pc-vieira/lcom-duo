#ifndef _LCOM_LEADERBOARD_H_
#define _LCOM_LEADERBOARD_H_

#include <stdint.h>
#include <stdbool.h>

#define MAX_LEADERBOARD_ENTRIES 5

typedef struct {
    char name[10]; // 9 chars + null (fits up to 8 chars typed)
    int time_secs; // Score (completion time in seconds)
    uint8_t day;
    uint8_t month;
    uint8_t year;
    uint8_t hour;
    uint8_t min;
} LeaderboardEntry;

/**
 * @brief Loads the leaderboard entries from file
 * @param entries Array of entries to fill
 * @param num_entries Pointer to store the number of loaded entries
 * @return 0 on success, non-zero on failure
 */
int leaderboard_load(LeaderboardEntry *entries, int *num_entries);

/**
 * @brief Saves the leaderboard entries to file
 * @param entries Array of entries to write
 * @param num_entries Number of entries to write
 * @return 0 on success, non-zero on failure
 */
int leaderboard_save(const LeaderboardEntry *entries, int num_entries);

/**
 * @brief Adds a new score entry to the leaderboard, sorts them, and saves the top 5
 * @param name The 3-character name
 * @param time_secs Completion time in seconds
 * @return 0 on success, non-zero on failure
 */
int leaderboard_add_entry(const char *name, int time_secs);

#endif // _LCOM_LEADERBOARD_H_
