#include "map_loader.h"
#include <stdio.h>
#include <string.h>

int map_load(const char *path, LevelData *level_out) {
    if (!path || !level_out) return -1;

    FILE *fp = fopen(path, "r");
    if (!fp) return -1;

    // Initialize with safe defaults
    level_out->num_platforms = 0;
    level_out->p1_spawn_x = 100;
    level_out->p1_spawn_y = 100;
    level_out->p2_spawn_x = 600;
    level_out->p2_spawn_y = 100;
    level_out->exit_x = 750;
    level_out->exit_y = 420;
    level_out->exit_width = 30;
    level_out->exit_height = 80;

    char line[128];
    while (fgets(line, sizeof(line), fp)) {
        // Skip comments and empty lines
        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') continue;

        char directive[16];
        int a, b, c, d;

        if (sscanf(line, "%15s %d %d %d %d", directive, &a, &b, &c, &d) >= 1) {
            if (strcmp(directive, "P") == 0 || strcmp(directive, "LAVA") == 0 ||
                strcmp(directive, "WATER") == 0 || strcmp(directive, "ACID") == 0) {
                if (level_out->num_platforms >= MAX_AABBS) {
                    fclose(fp);
                    return -2; // Too many platforms
                }
                AABB *plat = &level_out->platforms[level_out->num_platforms];
                plat->x = a;
                plat->y = b;
                plat->width = c;
                plat->height = d;

                if (strcmp(directive, "P") == 0)
                    level_out->platform_types[level_out->num_platforms] = TILE_STONE;
                else if (strcmp(directive, "LAVA") == 0)
                    level_out->platform_types[level_out->num_platforms] = TILE_LAVA;
                else if (strcmp(directive, "WATER") == 0)
                    level_out->platform_types[level_out->num_platforms] = TILE_WATER;
                else if (strcmp(directive, "ACID") == 0)
                    level_out->platform_types[level_out->num_platforms] = TILE_ACID;

                level_out->num_platforms++;
            }
            else if (strcmp(directive, "SPAWN1") == 0) {
                level_out->p1_spawn_x = a;
                level_out->p1_spawn_y = b;
            }
            else if (strcmp(directive, "SPAWN2") == 0) {
                level_out->p2_spawn_x = a;
                level_out->p2_spawn_y = b;
            }
            else if (strcmp(directive, "EXIT") == 0) {
                level_out->exit_x = a;
                level_out->exit_y = b;
                level_out->exit_width = c;
                level_out->exit_height = d;
            }
        }
    }

    fclose(fp);
    return 0;
}
