#include "state.h"
#include "video_gr.h"
#include "physics.h"
#include "lab5/video.h"
#include "xpms.h"
#include "text_renderer.h"
#include "map_loader.h"
#include "rtc.h"
#include "leaderboard.h"

static GameState current_state = STATE_MENU;
static bool game_running = true;
static Cursor menu_cursor;
static Player p1;
static Player p2;
static Button play_button;
static Button exit_button;
static Button leaderboard_button; // Added
static Button lb_back_button;      // Added
static Button level1_button;
static Button level2_button;
static Button level3_button;
static Button back_button;
static Button next_level_button;
static Button lc_menu_button;
static Button pause_resume_button;
static Button pause_restart_button;
static Button pause_menu_button;
static int selected_level = 1;

// Time & Leaderboard state
static int game_time_elapsed_secs = 0;
static int timer_tick_counter = 0;
static int total_game_time = 0;
static char player_name[10] = "";
static int player_name_len = 0;
static LeaderboardEntry leaderboard_cache[MAX_LEADERBOARD_ENTRIES];
static int num_leaderboard_entries = 0;
static bool full_campaign_run = false;

static AABB levels[MAX_AABBS];
static int num_levels = 4;

static PressurePlate plates[5];
static int num_plates = 2;

static Door doors[5];
static int num_doors = 2;

static Key keys[5];
static int num_keys = 2;

static Hazard hazards[10];
static int num_hazards = 3;

static int p1_start_x = 40;
static int p1_start_y = 100;
static int p2_start_x = 100;
static int p2_start_y = 100;
static int exit_x = 768;
static int exit_y = 420;
static int exit_width = 32;
static int exit_height = 80;

static Sprite *sp_fireboy = NULL;
static Sprite *sp_watergirl = NULL;
static Sprite *sp_stone = NULL;
static Sprite *sp_lava = NULL;
static Sprite *sp_water = NULL;
static Sprite *sp_acid = NULL;
static Sprite *sp_exit_door = NULL;
static Sprite *sp_cursor = NULL;

void init_game_state() {
    current_state = STATE_MENU;
    game_running = true;

    menu_cursor.x = SCREEN_WIDTH / 2;
    menu_cursor.y = SCREEN_HEIGHT / 2;
    menu_cursor.color = 0xFFFFFF; // White

    // Main Menu Buttons
    play_button.x = SCREEN_WIDTH / 2 - 100;
    play_button.y = 200;
    play_button.width = 200;
    play_button.height = 60;
    play_button.base_color = 0x008800;  // Dark Green
    play_button.hover_color = 0x00FF00; // Bright Green

    leaderboard_button.x = SCREEN_WIDTH / 2 - 100;
    leaderboard_button.y = 280;
    leaderboard_button.width = 200;
    leaderboard_button.height = 60;
    leaderboard_button.base_color = 0x004488;  // Dark Blue
    leaderboard_button.hover_color = 0x0066CC; // Bright Blue

    exit_button.x = SCREEN_WIDTH / 2 - 100;
    exit_button.y = 360;
    exit_button.width = 200;
    exit_button.height = 60;
    exit_button.base_color = 0x880000;  // Dark Red
    exit_button.hover_color = 0xFF0000; // Bright Red

    // Leaderboard Back Button
    lb_back_button.x = SCREEN_WIDTH / 2 - 100;
    lb_back_button.y = 500;
    lb_back_button.width = 200;
    lb_back_button.height = 60;
    lb_back_button.base_color = 0x880000;  // Dark Red
    lb_back_button.hover_color = 0xFF0000; // Bright Red

    // Load leaderboard cache
    leaderboard_load(leaderboard_cache, &num_leaderboard_entries);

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

    // Level Selection Buttons
    level1_button.x = SCREEN_WIDTH / 2 - 220;
    level1_button.y = SCREEN_HEIGHT / 2 - 80;
    level1_button.width = 130;
    level1_button.height = 60;
    level1_button.base_color = 0x008888;  // Dark Teal
    level1_button.hover_color = 0x00FFFF; // Bright Cyan

    level2_button.x = SCREEN_WIDTH / 2 - 65;
    level2_button.y = SCREEN_HEIGHT / 2 - 80;
    level2_button.width = 130;
    level2_button.height = 60;
    level2_button.base_color = 0x008888;  // Dark Teal
    level2_button.hover_color = 0x00FFFF; // Bright Cyan

    level3_button.x = SCREEN_WIDTH / 2 + 90;
    level3_button.y = SCREEN_HEIGHT / 2 - 80;
    level3_button.width = 130;
    level3_button.height = 60;
    level3_button.base_color = 0x008888;  // Dark Teal
    level3_button.hover_color = 0x00FFFF; // Bright Cyan

    back_button.x = SCREEN_WIDTH / 2 - 100;
    back_button.y = SCREEN_HEIGHT / 2 + 20;
    back_button.width = 200;
    back_button.height = 60;
    back_button.base_color = 0x880000;  // Dark Red
    back_button.hover_color = 0xFF0000; // Bright Red

    // Level Complete Buttons
    next_level_button.x = SCREEN_WIDTH / 2 - 190;
    next_level_button.y = 300;
    next_level_button.width = 170;
    next_level_button.height = 50;
    next_level_button.base_color = 0x008800;  // Dark Green
    next_level_button.hover_color = 0x00FF00; // Bright Green

    lc_menu_button.x = SCREEN_WIDTH / 2 + 20;
    lc_menu_button.y = 300;
    lc_menu_button.width = 170;
    lc_menu_button.height = 50;
    lc_menu_button.base_color = 0x880000;  // Dark Red
    lc_menu_button.hover_color = 0xFF0000; // Bright Red

    // Pause Buttons
    pause_resume_button.x = SCREEN_WIDTH / 2 - 100;
    pause_resume_button.y = 210;
    pause_resume_button.width = 200;
    pause_resume_button.height = 45;
    pause_resume_button.base_color = 0x008800;  // Dark Green
    pause_resume_button.hover_color = 0x00FF00; // Bright Green

    pause_restart_button.x = SCREEN_WIDTH / 2 - 100;
    pause_restart_button.y = 275;
    pause_restart_button.width = 200;
    pause_restart_button.height = 45;
    pause_restart_button.base_color = 0x006688;  // Dark Cyan/Blue
    pause_restart_button.hover_color = 0x00B3E6; // Bright Cyan/Blue

    pause_menu_button.x = SCREEN_WIDTH / 2 - 100;
    pause_menu_button.y = 340;
    pause_menu_button.width = 200;
    pause_menu_button.height = 45;
    pause_menu_button.base_color = 0x880000;  // Dark Red
    pause_menu_button.hover_color = 0xFF0000; // Bright Red

    p1.radius = 30;
    p1.color = 0x0000FF; // Blue
    p1.dead = false;

    p2.radius = 30;
    p2.color = 0xFF0000; // Red
    p2.dead = false;

    // Load Level 1 by default
    load_level(1);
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

void load_level(int level_num) {
    selected_level = level_num;

    LevelData data;
    char path[64];
    sprintf(path, "/home/lcom/labs/project/level%d.txt", level_num);
    if (map_load(path, &data) != 0) {
        printf("Failed to load map file %s\n", path);
        return;
    }

    // Copy Platforms
    num_levels = data.num_platforms;
    for (int i = 0; i < num_levels; i++) {
        levels[i] = data.platforms[i];
    }

    // Copy Hazards
    num_hazards = data.num_hazards;
    for (int i = 0; i < num_hazards; i++) {
        hazards[i] = data.hazards[i];
    }

    // Copy Plates
    num_plates = data.num_plates;
    for (int i = 0; i < num_plates; i++) {
        plates[i] = data.plates[i];
    }

    // Copy Doors
    num_doors = data.num_doors;
    for (int i = 0; i < num_doors; i++) {
        doors[i] = data.doors[i];
    }

    // Copy Keys
    num_keys = data.num_keys;
    for (int i = 0; i < num_keys; i++) {
        keys[i] = data.keys[i];
    }

    // Copy Spawns
    p1_start_x = data.p1_spawn_x;
    p1_start_y = data.p1_spawn_y;
    p2_start_x = data.p2_spawn_x;
    p2_start_y = data.p2_spawn_y;

    // Copy Exit Door
    exit_x = data.exit_x;
    exit_y = data.exit_y;
    exit_width = data.exit_width;
    exit_height = data.exit_height;

    // Call reset to apply spawns and state flags for the loaded level
    reset_current_level();
}

void reset_current_level() {
    p1.x = p1_start_x;
    p1.y = p1_start_y;
    p1.vx = 0;
    p1.vy = 0;
    p1.dead = false;

    p2.x = p2_start_x;
    p2.y = p2_start_y;
    p2.vx = 0;
    p2.vy = 0;
    p2.dead = false;

    for (int i = 0; i < num_plates; i++) {
        plates[i].pressed = false;
    }
    for (int i = 0; i < num_doors; i++) {
        doors[i].open = false;
    }
    for (int i = 0; i < num_keys; i++) {
        keys[i].collected = false;
    }

    game_time_elapsed_secs = 0;
    timer_tick_counter = 0;
}

static bool player_on_exit(Player *p) {
    int closestX = p->x;
    if (closestX < exit_x) closestX = exit_x;
    else if (closestX > exit_x + exit_width) closestX = exit_x + exit_width;

    int closestY = p->y;
    if (closestY < exit_y) closestY = exit_y;
    else if (closestY > exit_y + exit_height) closestY = exit_y + exit_height;

    int distanceX = p->x - closestX;
    int distanceY = p->y - closestY;

    return (distanceX * distanceX + distanceY * distanceY) < (p->radius * p->radius);
}

void update_game_state_tick(InputState *in) {
    if (current_state == STATE_GAMEPLAY) {
        // Run physics and update players positions
        update_physics(&p1, &p2, levels, num_levels, 
                       doors, num_doors, 
                       plates, num_plates, 
                       keys, num_keys, 
                       hazards, num_hazards, 
                       in);

        // Increment timer ticks (60 Hz)
        timer_tick_counter++;
        if (timer_tick_counter >= 60) {
            game_time_elapsed_secs++;
            timer_tick_counter = 0;
        }

        // Win/Level Complete condition: both players reach the exit zone, not dead, and all keys collected
        if (!p1.dead && !p2.dead && player_on_exit(&p1) && player_on_exit(&p2)) {
            bool all_keys_collected = true;
            for (int i = 0; i < num_keys; i++) {
                if (!keys[i].collected) {
                    all_keys_collected = false;
                    break;
                }
            }

            if (all_keys_collected) {
                total_game_time += game_time_elapsed_secs;
                if (selected_level < 3) {
                    current_state = STATE_LEVEL_COMPLETE;
                } else {
                    current_state = STATE_GAME_OVER;
                    player_name[0] = '\0';
                    player_name_len = 0;
                }
            }
        }
    }
}

void update_game_state_mouse(struct packet *pp) {
    if (current_state == STATE_MENU || current_state == STATE_LEVEL_SELECT || current_state == STATE_GAME_OVER || current_state == STATE_LEVEL_COMPLETE || current_state == STATE_PAUSE || current_state == STATE_LEADERBOARD) {
        // Update menu cursor coordinates based on packet deltas with 1.5x sensitivity
        menu_cursor.x += (pp->delta_x * 3) / 2;
        // Y delta is positive upwards, graphic screen coordinate is positive downwards
        menu_cursor.y -= (pp->delta_y * 3) / 2;

        // Clamp cursor coordinates to screen boundaries
        if (menu_cursor.x < 0) menu_cursor.x = 0;
        if (menu_cursor.x >= SCREEN_WIDTH) menu_cursor.x = SCREEN_WIDTH - 1;
        if (menu_cursor.y < 0) menu_cursor.y = 0;
        if (menu_cursor.y >= SCREEN_HEIGHT) menu_cursor.y = SCREEN_HEIGHT - 1;
    }

    if (current_state == STATE_MENU) {
        // Check for click actions
        if (pp->lb) {
            // Check if Play button is clicked -> Go to level select
            if (menu_cursor.x >= play_button.x && menu_cursor.x < play_button.x + play_button.width &&
                menu_cursor.y >= play_button.y && menu_cursor.y < play_button.y + play_button.height) {
                
                current_state = STATE_LEVEL_SELECT;
            }
            // Check if Leaderboard button is clicked
            else if (menu_cursor.x >= leaderboard_button.x && menu_cursor.x < leaderboard_button.x + leaderboard_button.width &&
                     menu_cursor.y >= leaderboard_button.y && menu_cursor.y < leaderboard_button.y + leaderboard_button.height) {
                // Refresh leaderboard cache
                leaderboard_load(leaderboard_cache, &num_leaderboard_entries);
                current_state = STATE_LEADERBOARD;
            }
            // Check if Exit button is clicked
            else if (menu_cursor.x >= exit_button.x && menu_cursor.x < exit_button.x + exit_button.width &&
                     menu_cursor.y >= exit_button.y && menu_cursor.y < exit_button.y + exit_button.height) {
                game_running = false;
            }
        }
    }
    else if (current_state == STATE_LEVEL_SELECT) {
        if (pp->lb) {
            // Check if Level 1 is clicked
            if (menu_cursor.x >= level1_button.x && menu_cursor.x < level1_button.x + level1_button.width &&
                menu_cursor.y >= level1_button.y && menu_cursor.y < level1_button.y + level1_button.height) {
                total_game_time = 0;
                full_campaign_run = true;
                load_level(1);
                current_state = STATE_GAMEPLAY;
            }
            // Check if Level 2 is clicked
            else if (menu_cursor.x >= level2_button.x && menu_cursor.x < level2_button.x + level2_button.width &&
                     menu_cursor.y >= level2_button.y && menu_cursor.y < level2_button.y + level2_button.height) {
                total_game_time = 0;
                full_campaign_run = false;
                load_level(2);
                current_state = STATE_GAMEPLAY;
            }
            // Check if Level 3 is clicked
            else if (menu_cursor.x >= level3_button.x && menu_cursor.x < level3_button.x + level3_button.width &&
                     menu_cursor.y >= level3_button.y && menu_cursor.y < level3_button.y + level3_button.height) {
                total_game_time = 0;
                full_campaign_run = false;
                load_level(3);
                current_state = STATE_GAMEPLAY;
            }
            // Check if Back is clicked
            else if (menu_cursor.x >= back_button.x && menu_cursor.x < back_button.x + back_button.width &&
                     menu_cursor.y >= back_button.y && menu_cursor.y < back_button.y + back_button.height) {
                current_state = STATE_MENU;
            }
        }
    }
    else if (current_state == STATE_GAME_OVER) {
        // Typing/Enter handles game over state, no menu cursor clicks
    }
    else if (current_state == STATE_LEADERBOARD) {
        if (pp->lb) {
            if (menu_cursor.x >= lb_back_button.x && menu_cursor.x < lb_back_button.x + lb_back_button.width &&
                menu_cursor.y >= lb_back_button.y && menu_cursor.y < lb_back_button.y + lb_back_button.height) {
                current_state = STATE_MENU;
            }
        }
    }
    else if (current_state == STATE_LEVEL_COMPLETE) {
        if (pp->lb) {
            // Next Level Button
            if (selected_level < 3 &&
                menu_cursor.x >= next_level_button.x && menu_cursor.x < next_level_button.x + next_level_button.width &&
                menu_cursor.y >= next_level_button.y && menu_cursor.y < next_level_button.y + next_level_button.height) {
                
                load_level(selected_level + 1);
                current_state = STATE_GAMEPLAY;
            }
            // Main Menu Button
            else if (menu_cursor.x >= lc_menu_button.x && menu_cursor.x < lc_menu_button.x + lc_menu_button.width &&
                     menu_cursor.y >= lc_menu_button.y && menu_cursor.y < lc_menu_button.y + lc_menu_button.height) {
                
                current_state = STATE_MENU;
            }
        }
    }
    else if (current_state == STATE_PAUSE) {
        if (pp->lb) {
            // 1. Resume Button
            if (menu_cursor.x >= pause_resume_button.x && menu_cursor.x < pause_resume_button.x + pause_resume_button.width &&
                menu_cursor.y >= pause_resume_button.y && menu_cursor.y < pause_resume_button.y + pause_resume_button.height) {
                
                current_state = STATE_GAMEPLAY;
            }
            // 2. Restart Button
            else if (menu_cursor.x >= pause_restart_button.x && menu_cursor.x < pause_restart_button.x + pause_restart_button.width &&
                     menu_cursor.y >= pause_restart_button.y && menu_cursor.y < pause_restart_button.y + pause_restart_button.height) {
                
                reset_current_level();
                current_state = STATE_GAMEPLAY;
            }
            // 3. Main Menu Button
            else if (menu_cursor.x >= pause_menu_button.x && menu_cursor.x < pause_menu_button.x + pause_menu_button.width &&
                     menu_cursor.y >= pause_menu_button.y && menu_cursor.y < pause_menu_button.y + pause_menu_button.height) {
                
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
        text_draw_string(386, play_button.y + 26, "PLAY", 0xFFFFFF);

        // 2. Draw Leaderboard Button
        bool hover_lb = (menu_cursor.x >= leaderboard_button.x && menu_cursor.x < leaderboard_button.x + leaderboard_button.width &&
                         menu_cursor.y >= leaderboard_button.y && menu_cursor.y < leaderboard_button.y + leaderboard_button.height);
        vg_draw_rectangle(leaderboard_button.x, leaderboard_button.y, leaderboard_button.width, leaderboard_button.height,
                          hover_lb ? leaderboard_button.hover_color : leaderboard_button.base_color);
        text_draw_string(358, leaderboard_button.y + 26, "LEADERBOARD", 0xFFFFFF);

        // 3. Draw Exit Button
        bool hover_exit = (menu_cursor.x >= exit_button.x && menu_cursor.x < exit_button.x + exit_button.width &&
                           menu_cursor.y >= exit_button.y && menu_cursor.y < exit_button.y + exit_button.height);
        vg_draw_rectangle(exit_button.x, exit_button.y, exit_button.width, exit_button.height,
                          hover_exit ? exit_button.hover_color : exit_button.base_color);
        text_draw_string(386, exit_button.y + 26, "EXIT", 0xFFFFFF);

        // 4. Draw Custom Cursor
        vg_draw_sprite(sp_cursor, menu_cursor.x - 8, menu_cursor.y - 8);
    } 
    else if (current_state == STATE_LEVEL_SELECT) {
        // Draw Level 1 Button
        bool hover_l1 = (menu_cursor.x >= level1_button.x && menu_cursor.x < level1_button.x + level1_button.width &&
                         menu_cursor.y >= level1_button.y && menu_cursor.y < level1_button.y + level1_button.height);
        vg_draw_rectangle(level1_button.x, level1_button.y, level1_button.width, level1_button.height,
                          hover_l1 ? level1_button.hover_color : level1_button.base_color);

        // Draw Level 2 Button
        bool hover_l2 = (menu_cursor.x >= level2_button.x && menu_cursor.x < level2_button.x + level2_button.width &&
                         menu_cursor.y >= level2_button.y && menu_cursor.y < level2_button.y + level2_button.height);
        vg_draw_rectangle(level2_button.x, level2_button.y, level2_button.width, level2_button.height,
                          hover_l2 ? level2_button.hover_color : level2_button.base_color);

        // Draw Level 3 Button
        bool hover_l3 = (menu_cursor.x >= level3_button.x && menu_cursor.x < level3_button.x + level3_button.width &&
                         menu_cursor.y >= level3_button.y && menu_cursor.y < level3_button.y + level3_button.height);
        vg_draw_rectangle(level3_button.x, level3_button.y, level3_button.width, level3_button.height,
                          hover_l3 ? level3_button.hover_color : level3_button.base_color);

        // Draw Back Button
        bool hover_back = (menu_cursor.x >= back_button.x && menu_cursor.x < back_button.x + back_button.width &&
                           menu_cursor.y >= back_button.y && menu_cursor.y < back_button.y + back_button.height);
        vg_draw_rectangle(back_button.x, back_button.y, back_button.width, back_button.height,
                          hover_back ? back_button.hover_color : back_button.base_color);

        // Draw Custom Crosshair Cursor
        int cx = menu_cursor.x;
        int cy = menu_cursor.y;
        
        vg_draw_hline(cx - 5, cy, 11, menu_cursor.color);
        for (int i = -5; i <= 5; i++) {
            vg_draw_pixel(cx, cy + i, menu_cursor.color);
        }
    }
    else if (current_state == STATE_GAMEPLAY || current_state == STATE_PAUSE) {
        // 1. Draw Floor (levels[0])
        for (int y = levels[0].y; y < levels[0].y + levels[0].height; y += 16) {
            for (int x = levels[0].x; x < levels[0].x + levels[0].width; x += 16) {
                vg_draw_sprite(sp_stone, x, y);
            }
        }

        // Draw Floating Platforms (levels[i] where i >= 3)
        for (int i = 3; i < num_levels; i++) {
            for (int y = levels[i].y; y < levels[i].y + levels[i].height; y += 16) {
                for (int x = levels[i].x; x < levels[i].x + levels[i].width; x += 16) {
                    vg_draw_sprite(sp_stone, x, y);
                }
            }
        }
        
        // 1.5. Draw Hazards (Lava, Water, Acid)
        for (int i = 0; i < num_hazards; i++) {
            Sprite *haz_sprite;
            if (hazards[i].type == HAZARD_LAVA) haz_sprite = sp_lava;
            else if (hazards[i].type == HAZARD_WATER) haz_sprite = sp_water;
            else haz_sprite = sp_acid;

            for (int x = hazards[i].bounds.x; x < hazards[i].bounds.x + hazards[i].bounds.width; x += 16) {
                vg_draw_sprite(haz_sprite, x, hazards[i].bounds.y);
            }
        }

        // 1.6. Draw Pressure Plates
        for (int i = 0; i < num_plates; i++) {
            uint32_t color = plates[i].pressed ? 0xFFFF00 : plates[i].color; // Yellow when pressed
            vg_draw_rectangle(plates[i].bounds.x, plates[i].bounds.y, plates[i].bounds.width, plates[i].bounds.height, color);
        }

        // 1.7. Draw Doors
        for (int i = 0; i < num_doors; i++) {
            if (!doors[i].open) {
                vg_draw_rectangle(doors[i].bounds.x, doors[i].bounds.y, doors[i].bounds.width, doors[i].bounds.height, doors[i].color);
            }
        }

        // 1.8. Draw Keys
        for (int i = 0; i < num_keys; i++) {
            if (!keys[i].collected) {
                vg_draw_circle(keys[i].x, keys[i].y, keys[i].radius, keys[i].color);
            }
        }

        // 2. Draw Exit Zone (Exit door)
        for (int y = exit_y; y < exit_y + exit_height; y += 16) {
            for (int x = exit_x; x < exit_x + exit_width; x += 16) {
                vg_draw_sprite(sp_exit_door, x, y);
            }
        }

        // 3. Draw Players (Scaled by 2)
        vg_draw_sprite_scaled(sp_fireboy, p1.x - 16, p1.y - 16, 2);
        vg_draw_sprite_scaled(sp_watergirl, p2.x - 16, p2.y - 16, 2);

        // 4. Draw Timer at Top Right
        int display_time = total_game_time + game_time_elapsed_secs;
        char time_str[16];
        sprintf(time_str, "TIME: %02d:%02d", display_time / 60, display_time % 60);
        text_draw_string(680, 20, time_str, 0xFFFFFF);

        // 5. Draw Death Banner if any player died
        if (p1.dead || p2.dead) {
            vg_draw_rectangle(0, 0, SCREEN_WIDTH, 40, 0xFF0000);
            text_draw_string(307, 16, "PLAYER DIED! PRESS 'R' TO RETRY", 0xFFFFFF);
        }

        // Draw Pause Menu overlay if game is paused
        if (current_state == STATE_PAUSE) {
            // Draw Pause Box (Dark Gray container box)
            vg_draw_rectangle(250, 150, 300, 300, 0x222222);

            text_draw_string(367, 175, "GAME PAUSED", 0x00FFFF); // Centered cyan title

            // 1. Resume Button
            bool hover_resume = (menu_cursor.x >= pause_resume_button.x && menu_cursor.x < pause_resume_button.x + pause_resume_button.width &&
                                 menu_cursor.y >= pause_resume_button.y && menu_cursor.y < pause_resume_button.y + pause_resume_button.height);
            vg_draw_rectangle(pause_resume_button.x, pause_resume_button.y, pause_resume_button.width, pause_resume_button.height,
                               hover_resume ? pause_resume_button.hover_color : pause_resume_button.base_color);
            text_draw_string(382, pause_resume_button.y + 18, "RESUME", 0xFFFFFF);

            // 2. Restart Button
            bool hover_restart = (menu_cursor.x >= pause_restart_button.x && menu_cursor.x < pause_restart_button.x + pause_restart_button.width &&
                                  menu_cursor.y >= pause_restart_button.y && menu_cursor.y < pause_restart_button.y + pause_restart_button.height);
            vg_draw_rectangle(pause_restart_button.x, pause_restart_button.y, pause_restart_button.width, pause_restart_button.height,
                               hover_restart ? pause_restart_button.hover_color : pause_restart_button.base_color);
            text_draw_string(379, pause_restart_button.y + 18, "RESTART", 0xFFFFFF);

            // 3. Main Menu Button
            bool hover_menu = (menu_cursor.x >= pause_menu_button.x && menu_cursor.x < pause_menu_button.x + pause_menu_button.width &&
                               menu_cursor.y >= pause_menu_button.y && menu_cursor.y < pause_menu_button.y + pause_menu_button.height);
            vg_draw_rectangle(pause_menu_button.x, pause_menu_button.y, pause_menu_button.width, pause_menu_button.height,
                               hover_menu ? pause_menu_button.hover_color : pause_menu_button.base_color);
            text_draw_string(373, pause_menu_button.y + 18, "MAIN MENU", 0xFFFFFF);

            // Draw Custom Cursor on top of pause overlay
            vg_draw_sprite(sp_cursor, menu_cursor.x - 8, menu_cursor.y - 8);
        }
    } 
    else if (current_state == STATE_GAME_OVER) {
        // Draw Game Over Screen (Gray container box)
        vg_draw_rectangle(200, 130, 400, 340, 0x333333); // Container Box

        text_draw_string(370, 160, "VICTORY!", 0x00FF00);

        char final_time_str[32];
        sprintf(final_time_str, "FINAL TIME: %02d:%02d", total_game_time / 60, total_game_time % 60);
        text_draw_string(320, 210, final_time_str, 0xFFFFFF);

        if (full_campaign_run) {
            text_draw_string(290, 260, "ENTER YOUR NAME:", 0xFFFFFF);

            char name_display[32];
            if (player_name_len == 0) {
                strcpy(name_display, "________");
            } else {
                strcpy(name_display, player_name);
            }
            text_draw_string(380, 310, name_display, 0x00FFFF);

            text_draw_string(307, 380, "PRESS ENTER TO SAVE", 0xFFFF00);
        } else {
            text_draw_string(270, 270, "COMPLETED LEVEL 3!", 0x00FFFF);
            text_draw_string(280, 340, "PRESS ENTER TO MENU", 0xFFFF00);
        }

        // Draw Custom Cursor in game over screen
        vg_draw_sprite(sp_cursor, menu_cursor.x - 8, menu_cursor.y - 8);
    }
    else if (current_state == STATE_LEVEL_COMPLETE) {
        // Draw Level Complete Screen (Gray container box)
        vg_draw_rectangle(180, 150, 440, 300, 0x333333); // Container Box

        text_draw_string(352, 200, "LEVEL COMPLETED!", 0x00FF00);

        // Next Level Button
        bool hover_next = (menu_cursor.x >= next_level_button.x && menu_cursor.x < next_level_button.x + next_level_button.width &&
                           menu_cursor.y >= next_level_button.y && menu_cursor.y < next_level_button.y + next_level_button.height);
        vg_draw_rectangle(next_level_button.x, next_level_button.y, next_level_button.width, next_level_button.height,
                          hover_next ? next_level_button.hover_color : next_level_button.base_color);
        text_draw_string(265, next_level_button.y + 21, "NEXT LEVEL", 0xFFFFFF);

        // Main Menu Button
        bool hover_menu = (menu_cursor.x >= lc_menu_button.x && menu_cursor.x < lc_menu_button.x + lc_menu_button.width &&
                           menu_cursor.y >= lc_menu_button.y && menu_cursor.y < lc_menu_button.y + lc_menu_button.height);
        vg_draw_rectangle(lc_menu_button.x, lc_menu_button.y, lc_menu_button.width, lc_menu_button.height,
                          hover_menu ? lc_menu_button.hover_color : lc_menu_button.base_color);
        text_draw_string(478, lc_menu_button.y + 21, "MAIN MENU", 0xFFFFFF);

        // Draw Custom Cursor
        vg_draw_sprite(sp_cursor, menu_cursor.x - 8, menu_cursor.y - 8);
    }
    else if (current_state == STATE_LEADERBOARD) {
        // Draw Leaderboard Screen
        vg_draw_rectangle(120, 60, 560, 480, 0x222222); // Container Box

        text_draw_string(280, 90, "LEADERBOARD / HIGH SCORES", 0xFFFF00);

        text_draw_string(160, 140, "RANK  NAME   TIME       DATE / TIME", 0x00FFFF);

        for (int i = 0; i < num_leaderboard_entries; i++) {
            char entry_str[64];
            sprintf(entry_str, " #%d    %s    %02d:%02d    %02d/%02d/20%02d  %02d:%02d", 
                    i + 1, 
                    leaderboard_cache[i].name, 
                    leaderboard_cache[i].time_secs / 60, 
                    leaderboard_cache[i].time_secs % 60, 
                    leaderboard_cache[i].day, 
                    leaderboard_cache[i].month, 
                    leaderboard_cache[i].year, 
                    leaderboard_cache[i].hour, 
                    leaderboard_cache[i].min);
            text_draw_string(160, 180 + i * 45, entry_str, 0xFFFFFF);
        }

        // Back Button
        bool hover_back = (menu_cursor.x >= lb_back_button.x && menu_cursor.x < lb_back_button.x + lb_back_button.width &&
                           menu_cursor.y >= lb_back_button.y && menu_cursor.y < lb_back_button.y + lb_back_button.height);
        vg_draw_rectangle(lb_back_button.x, lb_back_button.y, lb_back_button.width, lb_back_button.height,
                          hover_back ? lb_back_button.hover_color : lb_back_button.base_color);
        text_draw_string(386, lb_back_button.y + 26, "BACK", 0xFFFFFF);

        // Draw Custom Cursor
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

static char scancode_to_char(uint16_t scancode) {
    switch (scancode) {
        case 0x1E: return 'A'; case 0x30: return 'B'; case 0x2E: return 'C';
        case 0x20: return 'D'; case 0x12: return 'E'; case 0x21: return 'F';
        case 0x22: return 'G'; case 0x23: return 'H'; case 0x17: return 'I';
        case 0x24: return 'J'; case 0x25: return 'K'; case 0x26: return 'L';
        case 0x32: return 'M'; case 0x31: return 'N'; case 0x18: return 'O';
        case 0x19: return 'P'; case 0x10: return 'Q'; case 0x13: return 'R';
        case 0x1F: return 'S'; case 0x14: return 'T'; case 0x16: return 'U';
        case 0x2F: return 'V'; case 0x11: return 'W'; case 0x2D: return 'X';
        case 0x15: return 'Y'; case 0x2C: return 'Z';
        default: return 0;
    }
}

void handle_menu_kbd(uint16_t scancode) {
    if (current_state == STATE_GAME_OVER) {
        // Ignore break codes (high bit set)
        if (scancode & BIT(7)) return;

        if (scancode == 0x0E) { // Backspace
            if (player_name_len > 0) {
                player_name_len--;
                player_name[player_name_len] = '\0';
            }
        }
        else if (scancode == 0x1C) { // Enter
            if (full_campaign_run) {
                if (player_name_len >= 1) { // Require at least 1 character to save
                    // Save to leaderboard
                    leaderboard_add_entry(player_name, total_game_time);
                    // Refresh leaderboard cache
                    leaderboard_load(leaderboard_cache, &num_leaderboard_entries);
                    // Transition to leaderboard screen
                    current_state = STATE_LEADERBOARD;
                }
            } else {
                current_state = STATE_MENU;
            }
        }
        else {
            char c = scancode_to_char(scancode);
            if (c != 0 && player_name_len < 8) { // Allow up to 8 characters name input
                player_name[player_name_len] = c;
                player_name_len++;
                player_name[player_name_len] = '\0';
            }
        }
    }
}
