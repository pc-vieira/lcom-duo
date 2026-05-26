#ifndef _LCOM_MAP_LOADER_H_
#define _LCOM_MAP_LOADER_H_

#include "model.h"

#define MAX_AABBS 64

/**
 * @brief Container for a loaded level's data
 */
typedef struct {
    AABB platforms[MAX_AABBS];  /*!< Array of platform/wall AABBs */
    int  num_platforms;         /*!< Number of loaded platforms */
    int  p1_spawn_x;            /*!< Player 1 spawn X coordinate */
    int  p1_spawn_y;            /*!< Player 1 spawn Y coordinate */
    int  p2_spawn_x;            /*!< Player 2 spawn X coordinate */
    int  p2_spawn_y;            /*!< Player 2 spawn Y coordinate */
    int  exit_x;                /*!< Exit door X coordinate */
    int  exit_y;                /*!< Exit door Y coordinate */
    int  exit_width;            /*!< Exit door width */
    int  exit_height;           /*!< Exit door height */
} LevelData;

/**
 * @brief Loads a level from a text file into a LevelData struct
 *
 * File format (one directive per line):
 *   P x y w h      -> platform AABB
 *   SPAWN1 x y     -> Player 1 spawn point
 *   SPAWN2 x y     -> Player 2 spawn point
 *   EXIT x y w h   -> Exit door position
 *   # comment      -> ignored
 *
 * @param path      Path to the level text file (MINIX filesystem path)
 * @param level_out Pointer to the LevelData struct to populate
 * @return 0 on success, non-zero on error (file not found, too many platforms)
 */
int map_load(const char *path, LevelData *level_out);

#endif // _LCOM_MAP_LOADER_H_
