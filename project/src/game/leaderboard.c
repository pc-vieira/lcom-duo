#include "leaderboard.h"
#include "rtc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LEADERBOARD_FILE "/home/lcom/labs/project/leaderboard.txt"

int leaderboard_load(LeaderboardEntry *entries, int *num_entries) {
    if (entries == NULL || num_entries == NULL) return -1;
    *num_entries = 0;

    FILE *f = fopen(LEADERBOARD_FILE, "r");
    if (f == NULL) {
        // If file doesn't exist, it's fine, we return 0 entries
        return 0;
    }

    int count = 0;
    while (count < MAX_LEADERBOARD_ENTRIES) {
        char name[16];
        int time_secs;
        unsigned int day, month, year, hour, min;
        
        int read = fscanf(f, "%15s %d %u %u %u %u %u\n", name, &time_secs, &day, &month, &year, &hour, &min);
        if (read != 7) {
            break;
        }

        strncpy(entries[count].name, name, 8);
        entries[count].name[8] = '\0';
        entries[count].time_secs = time_secs;
        entries[count].day = (uint8_t)day;
        entries[count].month = (uint8_t)month;
        entries[count].year = (uint8_t)year;
        entries[count].hour = (uint8_t)hour;
        entries[count].min = (uint8_t)min;
        count++;
    }

    fclose(f);
    *num_entries = count;
    return 0;
}

int leaderboard_save(const LeaderboardEntry *entries, int num_entries) {
    if (entries == NULL) return -1;

    FILE *f = fopen(LEADERBOARD_FILE, "w");
    if (f == NULL) {
        printf("Failed to open leaderboard file for writing\n");
        return -1;
    }

    for (int i = 0; i < num_entries; i++) {
        fprintf(f, "%s %d %u %u %u %u %u\n", 
                entries[i].name, 
                entries[i].time_secs, 
                (unsigned int)entries[i].day, 
                (unsigned int)entries[i].month, 
                (unsigned int)entries[i].year, 
                (unsigned int)entries[i].hour, 
                (unsigned int)entries[i].min);
    }

    fclose(f);
    return 0;
}

static int compare_entries(const void *a, const void *b) {
    const LeaderboardEntry *entryA = (const LeaderboardEntry *)a;
    const LeaderboardEntry *entryB = (const LeaderboardEntry *)b;
    // Lower time (faster) is better
    return entryA->time_secs - entryB->time_secs;
}

int leaderboard_add_entry(const char *name, int time_secs) {
    LeaderboardEntry entries[MAX_LEADERBOARD_ENTRIES + 1];
    int num_entries = 0;

    // Load current entries
    leaderboard_load(entries, &num_entries);

    // Get time from RTC
    rtc_time_t current_time;
    if (rtc_read_time(&current_time) != 0) {
        // Fallback if RTC read fails
        current_time.day = 1;
        current_time.month = 1;
        current_time.year = 26;
        current_time.hour = 0;
        current_time.min = 0;
    }

    // Add new entry
    LeaderboardEntry new_entry;
    strncpy(new_entry.name, name, 8);
    new_entry.name[8] = '\0';
    new_entry.time_secs = time_secs;
    new_entry.day = current_time.day;
    new_entry.month = current_time.month;
    new_entry.year = current_time.year;
    new_entry.hour = current_time.hour;
    new_entry.min = current_time.min;

    entries[num_entries] = new_entry;
    num_entries++;

    // Sort entries
    qsort(entries, num_entries, sizeof(LeaderboardEntry), compare_entries);

    // Keep top 5
    if (num_entries > MAX_LEADERBOARD_ENTRIES) {
        num_entries = MAX_LEADERBOARD_ENTRIES;
    }

    // Save entries
    return leaderboard_save(entries, num_entries);
}
