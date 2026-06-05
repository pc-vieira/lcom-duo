#include "map_loader.h"
#include <stdio.h>
#include <string.h>

int map_load(const char *path, LevelData *level_out) {
    if (!path || !level_out) return -1;

    FILE *fp = fopen(path, "r");
    if (!fp) return -1;

    // Initialize counters and spawn/exit defaults
    level_out->num_platforms = 0;
    level_out->num_hazards = 0;
    level_out->num_plates = 0;
    level_out->num_doors = 0;
    level_out->num_keys = 0;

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
        if (sscanf(line, "%15s", directive) != 1) continue;

        int x, y, w, h, val1;

        if (strcmp(directive, "P") == 0) {
            if (sscanf(line, "%*s %d %d %d %d", &x, &y, &w, &h) == 4) {
                if (level_out->num_platforms < MAX_AABBS) {
                    AABB *plat = &level_out->platforms[level_out->num_platforms];
                    plat->x = x;
                    plat->y = y;
                    plat->width = w;
                    plat->height = h;
                    level_out->num_platforms++;
                }
            }
        }
        else if (strcmp(directive, "LAVA") == 0 || strcmp(directive, "WATER") == 0 || strcmp(directive, "ACID") == 0) {
            if (sscanf(line, "%*s %d %d %d %d", &x, &y, &w, &h) == 4) {
                if (level_out->num_hazards < 10) {
                    Hazard *haz = &level_out->hazards[level_out->num_hazards];
                    haz->bounds.x = x;
                    haz->bounds.y = y;
                    haz->bounds.width = w;
                    haz->bounds.height = h;
                    if (strcmp(directive, "LAVA") == 0) haz->type = HAZARD_LAVA;
                    else if (strcmp(directive, "WATER") == 0) haz->type = HAZARD_WATER;
                    else haz->type = HAZARD_ACID;
                    level_out->num_hazards++;
                }
            }
        }
        else if (strcmp(directive, "KEY") == 0) {
            if (sscanf(line, "%*s %d %d %d %i", &x, &y, &w, &val1) == 4) { // w is radius, val1 is color hex
                if (level_out->num_keys < 5) {
                    Key *key = &level_out->keys[level_out->num_keys];
                    key->x = x;
                    key->y = y;
                    key->radius = w;
                    key->color = (uint32_t)val1;
                    key->collected = false;
                    level_out->num_keys++;
                }
            }
        }
        else if (strcmp(directive, "PLATE") == 0) {
            if (sscanf(line, "%*s %d %d %d %d %i", &x, &y, &w, &h, &val1) == 5) { // val1 is color hex
                if (level_out->num_plates < 5) {
                    PressurePlate *plate = &level_out->plates[level_out->num_plates];
                    plate->bounds.x = x;
                    plate->bounds.y = y;
                    plate->bounds.width = w;
                    plate->bounds.height = h;
                    plate->color = (uint32_t)val1;
                    plate->pressed = false;
                    level_out->num_plates++;
                }
            }
        }
        else if (strcmp(directive, "DOOR") == 0) {
            int idx1 = -1, idx2 = -1;
            if (sscanf(line, "%*s %d %d %d %d %i %d %d", &x, &y, &w, &h, &val1, &idx1, &idx2) >= 6) { // val1 is color, idx1 & idx2 are trigger plate idxs
                if (level_out->num_doors < 5) {
                    Door *door = &level_out->doors[level_out->num_doors];
                    door->bounds.x = x;
                    door->bounds.y = y;
                    door->bounds.width = w;
                    door->bounds.height = h;
                    door->color = (uint32_t)val1;
                    door->trigger_plate_idx = idx1;
                    door->trigger_plate_idx2 = idx2;
                    door->open = false;
                    level_out->num_doors++;
                }
            }
        }
        else if (strcmp(directive, "SPAWN1") == 0) {
            if (sscanf(line, "%*s %d %d", &x, &y) == 2) {
                level_out->p1_spawn_x = x;
                level_out->p1_spawn_y = y;
            }
        }
        else if (strcmp(directive, "SPAWN2") == 0) {
            if (sscanf(line, "%*s %d %d", &x, &y) == 2) {
                level_out->p2_spawn_x = x;
                level_out->p2_spawn_y = y;
            }
        }
        else if (strcmp(directive, "EXIT") == 0) {
            if (sscanf(line, "%*s %d %d %d %d", &x, &y, &w, &h) == 4) {
                level_out->exit_x = x;
                level_out->exit_y = y;
                level_out->exit_width = w;
                level_out->exit_height = h;
            }
        }
    }

    fclose(fp);
    return 0;
}
