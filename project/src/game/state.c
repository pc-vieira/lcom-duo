#include "state.h"
#include "video_gr.h"
#include "physics.h"
#include "lab5/video.h"
#include "xpms.h"
#include "text_renderer.h"
#include "map_loader.h"

static GameState current_state = STATE_MENU;
static bool game_running = true;
static Cursor menu_cursor;
static Player p1;
static Player p2;
static Button play_button;
static Button exit_button;

static LevelData current_level;
static int current_level_number = 1;

static Sprite *sp_fireboy = NULL;
static Sprite *sp_watergirl = NULL;
static Sprite *sp_stone = NULL;
static Sprite *sp_lava = NULL;
static Sprite *sp_water = NULL;
static Sprite *sp_acid = NULL;
static Sprite *sp_exit_door = NULL;
static Sprite *sp_cursor = NULL;

static void load_level_by_number(int num) {
    char path[128];
    sprintf(path, "level%d.txt", num);
    
    char fallback_path[128];
    sprintf(fallback_path, "/home/lcom/labs/shared/project/level%d.txt", num);

    if (map_load(path, &current_level) != 0) {
        if (map_load(fallback_path, &current_level) != 0) {
            // Default Level Setup
            current_level.num_platforms = 0;
            current_level.platforms[0] = (AABB){ .x = 0, .y = 500, .width = 800, .height = 100 };
            current_level.platform_types[0] = TILE_STONE;
            current_level.platforms[1] = (AABB){ .x = 300, .y = 350, .width = 200, .height = 32 };
            current_level.platform_types[1] = TILE_STONE;
            current_level.platforms[2] = (AABB){ .x = -50, .y = 0, .width = 50, .height = 600 };
            current_level.platform_types[2] = TILE_STONE;
            current_level.platforms[3] = (AABB){ .x = 800, .y = 0, .width = 50, .height = 600 };
            current_level.platform_types[3] = TILE_STONE;
            current_level.num_platforms = 4;
            current_level.p1_spawn_x = 200;
            current_level.p1_spawn_y = 100;
            current_level.p2_spawn_x = 600;
            current_level.p2_spawn_y = 100;
            current_level.exit_x = 750;
            current_level.exit_y = 420;
            current_level.exit_width = 30;
            current_level.exit_height = 80;
        }
    }

    p1.x = current_level.p1_spawn_x;
    p1.y = current_level.p1_spawn_y;
    p1.vx = 0;
    p1.vy = 0;
    p1.radius = 16;
    p1.color = 0x0000FF; // Blue

    p2.x = current_level.p2_spawn_x;
    p2.y = current_level.p2_spawn_y;
    p2.vx = 0;
    p2.vy = 0;
    p2.radius = 16;
    p2.color = 0xFF0000; // Red
}

void init_game_state() {
    current_state = STATE_MENU;
    game_running = true;

    menu_cursor.x = SCREEN_WIDTH / 2;
    menu_cursor.y = SCREEN_HEIGHT / 2;
    menu_cursor.color = 0xFFFFFF; // White

    play_button.x = SCREEN_WIDTH / 2 - 100;
    play_button.y = SCREEN_HEIGHT / 2 - 80;
    play_button.width = 200;
    play_button.height = 60;
    play_button.base_color = 0x008800;  // Dark Green
    play_button.hover_color = 0x00FF00; // Bright Green

    exit_button.x = SCREEN_WIDTH / 2 - 100;
    exit_button.y = SCREEN_HEIGHT / 2 + 20;
    exit_button.width = 200;
    exit_button.height = 60;
    exit_button.base_color = 0x880000;  // Dark Red
    exit_button.hover_color = 0xFF0000; // Bright Red

    current_level_number = 1;
    load_level_by_number(current_level_number);

    // Pre-load all sprite assets
    if (sp_fireboy == NULL) {
        sp_fireboy = create_sprite(fireboy_xpm);
        sp_watergirl = create_sprite(watergirl_xpm);
        sp_stone = create_sprite(stone_tile_xpm);
        sp_lava = create_sprite(lava_tile_xpm);
        sp_water = create_sprite(water_tile_xpm);
        sp_acid = create_sprite(acid_tile_xpm);
        sp_exit_door = create_sprite(exit_door_xpm);
        sp_cursor = create_sprite(cursor_xpm);
    }
}

void cleanup_game_state() {
    if (sp_fireboy != NULL) {
        destroy_sprite(sp_fireboy);
        sp_fireboy = NULL;
    }
    if (sp_watergirl != NULL) {
        destroy_sprite(sp_watergirl);
        sp_watergirl = NULL;
    }
    if (sp_stone != NULL) {
        destroy_sprite(sp_stone);
        sp_stone = NULL;
    }
    if (sp_lava != NULL) {
        destroy_sprite(sp_lava);
        sp_lava = NULL;
    }
    if (sp_water != NULL) {
        destroy_sprite(sp_water);
        sp_water = NULL;
    }
    if (sp_acid != NULL) {
        destroy_sprite(sp_acid);
        sp_acid = NULL;
    }
    if (sp_exit_door != NULL) {
        destroy_sprite(sp_exit_door);
        sp_exit_door = NULL;
    }
    if (sp_cursor != NULL) {
        destroy_sprite(sp_cursor);
        sp_cursor = NULL;
    }
}

void update_game_state_tick(InputState *in) {
    if (current_state == STATE_GAMEPLAY) {
        // Run physics and update players positions
        update_physics(&p1, &p2, current_level.platforms, current_level.num_platforms, in);

        // Win/Level Complete condition: both players reach the exit zone (exit door box)
        bool p1_in_exit = (p1.x + p1.radius >= current_level.exit_x && p1.x - p1.radius <= current_level.exit_x + current_level.exit_width &&
                           p1.y + p1.radius >= current_level.exit_y && p1.y - p1.radius <= current_level.exit_y + current_level.exit_height);
        bool p2_in_exit = (p2.x + p2.radius >= current_level.exit_x && p2.x - p2.radius <= current_level.exit_x + current_level.exit_width &&
                           p2.y + p2.radius >= current_level.exit_y && p2.y - p2.radius <= current_level.exit_y + current_level.exit_height);
        if (p1_in_exit && p2_in_exit) {
            if (current_level_number == 1) {
                current_level_number = 2;
                load_level_by_number(current_level_number);
            } else if (current_level_number == 2) {
                current_level_number = 3;
                load_level_by_number(current_level_number);
            } else {
                current_state = STATE_GAME_OVER;
            }
        }
    }
}

void update_game_state_mouse(struct packet *pp) {
    if (current_state == STATE_MENU || current_state == STATE_GAME_OVER) {
        // Update menu cursor coordinates based on packet deltas
        menu_cursor.x += pp->delta_x;
        // Y delta is positive upwards, graphic screen coordinate is positive downwards
        menu_cursor.y -= pp->delta_y;

        // Clamp cursor coordinates to screen boundaries
        if (menu_cursor.x < 0) menu_cursor.x = 0;
        if (menu_cursor.x >= SCREEN_WIDTH) menu_cursor.x = SCREEN_WIDTH - 1;
        if (menu_cursor.y < 0) menu_cursor.y = 0;
        if (menu_cursor.y >= SCREEN_HEIGHT) menu_cursor.y = SCREEN_HEIGHT - 1;
    }

    if (current_state == STATE_MENU) {
        // Check for click actions
        if (pp->lb) {
            // Check if Play button is clicked
            if (menu_cursor.x >= play_button.x && menu_cursor.x < play_button.x + play_button.width &&
                menu_cursor.y >= play_button.y && menu_cursor.y < play_button.y + play_button.height) {
                
                // Reset to level 1 for a new game
                current_level_number = 1;
                load_level_by_number(current_level_number);
                
                current_state = STATE_GAMEPLAY;
            }
            // Check if Exit button is clicked
            else if (menu_cursor.x >= exit_button.x && menu_cursor.x < exit_button.x + exit_button.width &&
                     menu_cursor.y >= exit_button.y && menu_cursor.y < exit_button.y + exit_button.height) {
                game_running = false;
            }
        }
    }
    else if (current_state == STATE_GAME_OVER) {
        // Click on victory button (gold box: x=350, y=270, w=100, h=60) returns to menu
        if (pp->lb) {
            if (menu_cursor.x >= 350 && menu_cursor.x < 450 &&
                menu_cursor.y >= 270 && menu_cursor.y < 330) {
                current_state = STATE_MENU;
            }
        }
    }
}

void draw_current_state() {
    if (current_state == STATE_MENU) {
        // Draw LCOM DUO Title
        text_draw_string(372, 100, "LCOM DUO", 0xFFFFFF);

        // 1. Draw Play Button
        bool hover_play = (menu_cursor.x >= play_button.x && menu_cursor.x < play_button.x + play_button.width &&
                           menu_cursor.y >= play_button.y && menu_cursor.y < play_button.y + play_button.height);
        vg_draw_rectangle(play_button.x, play_button.y, play_button.width, play_button.height,
                          hover_play ? play_button.hover_color : play_button.base_color);
        text_draw_string(386, 246, "PLAY", 0xFFFFFF);

        // 2. Draw Exit Button
        bool hover_exit = (menu_cursor.x >= exit_button.x && menu_cursor.x < exit_button.x + exit_button.width &&
                           menu_cursor.y >= exit_button.y && menu_cursor.y < exit_button.y + exit_button.height);
        vg_draw_rectangle(exit_button.x, exit_button.y, exit_button.width, exit_button.height,
                          hover_exit ? exit_button.hover_color : exit_button.base_color);
        text_draw_string(386, 346, "EXIT", 0xFFFFFF);

        // 3. Draw Custom Cursor
        vg_draw_sprite(sp_cursor, menu_cursor.x - 8, menu_cursor.y - 8);
    } 
    else if (current_state == STATE_GAMEPLAY) {
        // 1. Draw Visible Platforms
        for (int i = 0; i < current_level.num_platforms; i++) {
            AABB *plat = &current_level.platforms[i];
            
            // Skip offscreen platforms (invisible walls)
            if (plat->x < 0 || plat->x >= SCREEN_WIDTH) continue;

            uint8_t type = current_level.platform_types[i];
            Sprite *tile_sprite;
            if (type == TILE_LAVA) tile_sprite = sp_lava;
            else if (type == TILE_WATER) tile_sprite = sp_water;
            else if (type == TILE_ACID) tile_sprite = sp_acid;
            else tile_sprite = sp_stone;

            // Tile the 16x16 Sprite inside the platform width and height
            for (int y = plat->y; y < plat->y + plat->height; y += 16) {
                for (int x = plat->x; x < plat->x + plat->width; x += 16) {
                    vg_draw_sprite(tile_sprite, x, y);
                }
            }
        }
        
        // 2. Draw Exit Zone (door)
        for (int y = current_level.exit_y; y < current_level.exit_y + current_level.exit_height; y += 16) {
            for (int x = current_level.exit_x; x < current_level.exit_x + current_level.exit_width; x += 16) {
                vg_draw_sprite(sp_exit_door, x, y);
            }
        }

        // 3. Draw Players (Scaled by 2)
        vg_draw_sprite_scaled(sp_fireboy, p1.x - 16, p1.y - 16, 2);
        vg_draw_sprite_scaled(sp_watergirl, p2.x - 16, p2.y - 16, 2);
    } 
    else if (current_state == STATE_GAME_OVER) {
        // Draw Game Over Screen (Gray container box)
        vg_draw_rectangle(200, 150, 400, 300, 0x333333); // Container Box

        text_draw_string(370, 200, "VICTORY!", 0x00FF00);

        // Draw a central Victory Box (Gold colored rectangle) to indicate victory (with hover highlight)
        bool hover_victory = (menu_cursor.x >= 350 && menu_cursor.x < 450 &&
                              menu_cursor.y >= 270 && menu_cursor.y < 330);
        vg_draw_rectangle(350, 270, 100, 60, hover_victory ? 0xFFD700 : 0xD4AF37);
        text_draw_string(386, 296, "MENU", 0x000000);

        // Draw Custom Cursor in game over screen
        vg_draw_sprite(sp_cursor, menu_cursor.x - 8, menu_cursor.y - 8);
    }
}

GameState get_current_state() {
    return current_state;
}

void set_current_state(GameState state) {
    current_state = state;
}

bool is_game_running() {
    return game_running;
}
