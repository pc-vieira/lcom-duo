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

static Sprite *sp_key_red = NULL;
static Sprite *sp_key_blue = NULL;
static Sprite *sp_door_tile = NULL;
static Sprite *sp_plate_unpressed = NULL;
static Sprite *sp_plate_pressed = NULL;
static Sprite *sp_btn_200x60_normal = NULL;
static Sprite *sp_btn_200x60_hover = NULL;
static Sprite *sp_btn_200x50_normal = NULL;
static Sprite *sp_btn_200x50_hover = NULL;
static Sprite *sp_btn_130x60_normal = NULL;
static Sprite *sp_btn_130x60_hover = NULL;
static Sprite *sp_btn_100x60_normal = NULL;
static Sprite *sp_btn_100x60_hover = NULL;
static Sprite *sp_victory_panel = NULL;
static Sprite *sp_death_banner = NULL;
static Sprite *sp_bg_brick = NULL;
static Sprite *sp_bg_torch = NULL;

static bool p1_facing_left = true;
static bool p2_facing_left = true;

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

        sp_key_red = create_sprite(key_red_xpm);
        sp_key_blue = create_sprite(key_blue_xpm);
        sp_door_tile = create_sprite(door_tile_xpm);
        sp_plate_unpressed = create_sprite(plate_unpressed_xpm);
        sp_plate_pressed = create_sprite(plate_pressed_xpm);
        sp_btn_200x60_normal = create_sprite(button_200x60_normal_xpm);
        sp_btn_200x60_hover = create_sprite(button_200x60_hover_xpm);
        sp_btn_200x50_normal = create_sprite(button_200x50_normal_xpm);
        sp_btn_200x50_hover = create_sprite(button_200x50_hover_xpm);
        sp_btn_130x60_normal = create_sprite(button_130x60_normal_xpm);
        sp_btn_130x60_hover = create_sprite(button_130x60_hover_xpm);
        sp_btn_100x60_normal = create_sprite(button_100x60_normal_xpm);
        sp_btn_100x60_hover = create_sprite(button_100x60_hover_xpm);
        sp_victory_panel = create_sprite(victory_panel_xpm);
        sp_death_banner = create_sprite(death_banner_xpm);
        sp_bg_brick = create_sprite(bg_brick_xpm);
        sp_bg_torch = create_sprite(bg_torch_xpm);

        if (!sp_fireboy) printf("Error loading fireboy XPM\n");
        if (!sp_watergirl) printf("Error loading watergirl XPM\n");
        if (!sp_stone) printf("Error loading stone tile XPM\n");
        if (!sp_lava) printf("Error loading lava tile XPM\n");
        if (!sp_water) printf("Error loading water tile XPM\n");
        if (!sp_acid) printf("Error loading acid tile XPM\n");
        if (!sp_exit_door) printf("Error loading exit door XPM\n");
        if (!sp_cursor) printf("Error loading cursor XPM\n");
        if (!sp_key_red) printf("Error loading key_red XPM\n");
        if (!sp_key_blue) printf("Error loading key_blue XPM\n");
        if (!sp_door_tile) printf("Error loading door_tile XPM\n");
        if (!sp_plate_unpressed) printf("Error loading plate_unpressed XPM\n");
        if (!sp_plate_pressed) printf("Error loading plate_pressed XPM\n");
        if (!sp_btn_200x60_normal) printf("Error loading button_200x60_normal XPM\n");
        if (!sp_btn_200x60_hover) printf("Error loading button_200x60_hover XPM\n");
        if (!sp_btn_200x50_normal) printf("Error loading button_200x50_normal XPM\n");
        if (!sp_btn_200x50_hover) printf("Error loading button_200x50_hover XPM\n");
        if (!sp_btn_130x60_normal) printf("Error loading button_130x60_normal XPM\n");
        if (!sp_btn_130x60_hover) printf("Error loading button_130x60_hover XPM\n");
        if (!sp_btn_100x60_normal) printf("Error loading button_100x60_normal XPM\n");
        if (!sp_btn_100x60_hover) printf("Error loading button_100x60_hover XPM\n");
        if (!sp_victory_panel) printf("Error loading victory_panel XPM\n");
        if (!sp_death_banner) printf("Error loading death_banner XPM\n");
        if (!sp_bg_brick) printf("Error loading bg_brick XPM\n");
        if (!sp_bg_torch) printf("Error loading bg_torch XPM\n");
    }

    // Level Selection Buttons
    level1_button.x = SCREEN_WIDTH / 2 - 145;
    level1_button.y = SCREEN_HEIGHT / 2 - 80;
    level1_button.width = 130;
    level1_button.height = 60;
    level1_button.base_color = 0x008888;  // Dark Teal
    level1_button.hover_color = 0x00FFFF; // Bright Cyan

    level2_button.x = SCREEN_WIDTH / 2 + 15;
    level2_button.y = SCREEN_HEIGHT / 2 - 80;
    level2_button.width = 130;
    level2_button.height = 60;
    level2_button.base_color = 0x008888;  // Dark Teal
    level2_button.hover_color = 0x00FFFF; // Bright Cyan

    back_button.x = SCREEN_WIDTH / 2 - 100;
    back_button.y = SCREEN_HEIGHT / 2 + 20;
    back_button.width = 200;
    back_button.height = 60;
    back_button.base_color = 0x880000;  // Dark Red
    back_button.hover_color = 0xFF0000; // Bright Red

    // Level Complete Buttons (Stacked vertically to fit sp_victory_panel)
    next_level_button.x = SCREEN_WIDTH / 2 - 100;
    next_level_button.y = 230;
    next_level_button.width = 200;
    next_level_button.height = 50;
    next_level_button.base_color = 0x008800;  // Dark Green
    next_level_button.hover_color = 0x00FF00; // Bright Green

    lc_menu_button.x = SCREEN_WIDTH / 2 - 100;
    lc_menu_button.y = 310;
    lc_menu_button.width = 200;
    lc_menu_button.height = 50;
    lc_menu_button.base_color = 0x880000;  // Dark Red
    lc_menu_button.hover_color = 0xFF0000; // Bright Red

    // Pause Buttons (Height adjusted to 50 to match pre-loaded sprites)
    pause_resume_button.x = SCREEN_WIDTH / 2 - 100;
    pause_resume_button.y = 200;
    pause_resume_button.width = 200;
    pause_resume_button.height = 50;
    pause_resume_button.base_color = 0x008800;  // Dark Green
    pause_resume_button.hover_color = 0x00FF00; // Bright Green

    pause_restart_button.x = SCREEN_WIDTH / 2 - 100;
    pause_restart_button.y = 270;
    pause_restart_button.width = 200;
    pause_restart_button.height = 50;
    pause_restart_button.base_color = 0x006688;  // Dark Cyan/Blue
    pause_restart_button.hover_color = 0x00B3E6; // Bright Cyan/Blue

    pause_menu_button.x = SCREEN_WIDTH / 2 - 100;
    pause_menu_button.y = 340;
    pause_menu_button.width = 200;
    pause_menu_button.height = 50;
    pause_menu_button.base_color = 0x880000;  // Dark Red
    pause_menu_button.hover_color = 0xFF0000; // Bright Red

    p1.radius = 16;
    p1.color = 0x0000FF; // Blue
    p1.dead = false;

    p2.radius = 16;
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
    if (sp_key_red != NULL) {
        destroy_sprite(sp_key_red);
        sp_key_red = NULL;
    }
    if (sp_key_blue != NULL) {
        destroy_sprite(sp_key_blue);
        sp_key_blue = NULL;
    }
    if (sp_door_tile != NULL) {
        destroy_sprite(sp_door_tile);
        sp_door_tile = NULL;
    }
    if (sp_plate_unpressed != NULL) {
        destroy_sprite(sp_plate_unpressed);
        sp_plate_unpressed = NULL;
    }
    if (sp_plate_pressed != NULL) {
        destroy_sprite(sp_plate_pressed);
        sp_plate_pressed = NULL;
    }
    if (sp_btn_200x60_normal != NULL) {
        destroy_sprite(sp_btn_200x60_normal);
        sp_btn_200x60_normal = NULL;
    }
    if (sp_btn_200x60_hover != NULL) {
        destroy_sprite(sp_btn_200x60_hover);
        sp_btn_200x60_hover = NULL;
    }
    if (sp_btn_200x50_normal != NULL) {
        destroy_sprite(sp_btn_200x50_normal);
        sp_btn_200x50_normal = NULL;
    }
    if (sp_btn_200x50_hover != NULL) {
        destroy_sprite(sp_btn_200x50_hover);
        sp_btn_200x50_hover = NULL;
    }
    if (sp_btn_130x60_normal != NULL) {
        destroy_sprite(sp_btn_130x60_normal);
        sp_btn_130x60_normal = NULL;
    }
    if (sp_btn_130x60_hover != NULL) {
        destroy_sprite(sp_btn_130x60_hover);
        sp_btn_130x60_hover = NULL;
    }
    if (sp_btn_100x60_normal != NULL) {
        destroy_sprite(sp_btn_100x60_normal);
        sp_btn_100x60_normal = NULL;
    }
    if (sp_btn_100x60_hover != NULL) {
        destroy_sprite(sp_btn_100x60_hover);
        sp_btn_100x60_hover = NULL;
    }
    if (sp_victory_panel != NULL) {
        destroy_sprite(sp_victory_panel);
        sp_victory_panel = NULL;
    }
    if (sp_death_banner != NULL) {
        destroy_sprite(sp_death_banner);
        sp_death_banner = NULL;
    }
    if (sp_bg_brick != NULL) {
        destroy_sprite(sp_bg_brick);
        sp_bg_brick = NULL;
    }
    if (sp_bg_torch != NULL) {
        destroy_sprite(sp_bg_torch);
        sp_bg_torch = NULL;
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
    reset_current_level(true);
}

void reset_current_level(bool reset_timer) {
    p1.x = p1_start_x;
    p1.y = p1_start_y;
    p1.vx = 0;
    p1.vy = 0;
    p1.dead = false;
    p1_facing_left = true;

    p2.x = p2_start_x;
    p2.y = p2_start_y;
    p2.vx = 0;
    p2.vy = 0;
    p2.dead = false;
    p2_facing_left = true;

    for (int i = 0; i < num_plates; i++) {
        plates[i].pressed = false;
    }
    for (int i = 0; i < num_doors; i++) {
        doors[i].open = false;
    }
    for (int i = 0; i < num_keys; i++) {
        keys[i].collected = false;
    }

    if (reset_timer) {
        game_time_elapsed_secs = 0;
        timer_tick_counter = 0;
    }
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

        // Update facing direction based on movement velocity
        if (p1.vx < 0) p1_facing_left = false;
        else if (p1.vx > 0) p1_facing_left = true;

        if (p2.vx < 0) p2_facing_left = false;
        else if (p2.vx > 0) p2_facing_left = true;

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
                if (selected_level < 2) {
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
            // Check if Back is clicked
            else if (menu_cursor.x >= back_button.x && menu_cursor.x < back_button.x + back_button.width &&
                     menu_cursor.y >= back_button.y && menu_cursor.y < back_button.y + back_button.height) {
                current_state = STATE_MENU;
            }
        }
    }
    else if (current_state == STATE_GAME_OVER) {
        // Typing/Enter handles game over state, but can click MENU if not campaign
        if (pp->lb && !full_campaign_run) {
            if (menu_cursor.x >= 350 && menu_cursor.x < 450 &&
                menu_cursor.y >= 290 && menu_cursor.y < 350) {
                current_state = STATE_MENU;
            }
        }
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
            if (selected_level < 2 &&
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
                
                reset_current_level(true);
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

static void draw_tiled_background() {
    if (sp_bg_brick != NULL) {
        uint32_t trans_color = xpm_transparency_color(XPM_8_8_8_8);
        for (int y = 0; y < SCREEN_HEIGHT; y += 64) {
            for (int x = 0; x < SCREEN_WIDTH; x += 64) {
                if (x + 64 <= SCREEN_WIDTH && y + 64 <= SCREEN_HEIGHT) {
                    vg_draw_sprite(sp_bg_brick, x, y);
                } else {
                    for (int i = 0; i < sp_bg_brick->height; i++) {
                        if (y + i >= SCREEN_HEIGHT) break;
                        for (int j = 0; j < sp_bg_brick->width; j++) {
                            if (x + j >= SCREEN_WIDTH) break;
                            uint32_t color = sp_bg_brick->map[i * sp_bg_brick->width + j];
                            if (color != trans_color) {
                                vg_draw_pixel(x + j, y + i, color);
                            }
                        }
                    }
                }
            }
        }
    }
}

void draw_current_state() {
    if (current_state == STATE_MENU) {
        // 1. Draw Tiled Brick Background
        draw_tiled_background();

        // 2. Styled container with Gold border
        vg_draw_rectangle(236, 146, 328, 308, 0xD4AF37); // Gold Border
        vg_draw_rectangle(240, 150, 320, 300, 0x0A0A14); // Dark Background

        // 3. Header title
        text_draw_string_scaled(316, 75, "LCOM DUO", 0xD4AF37, 3);

        // 4. Draw Play Button
        bool hover_play = (menu_cursor.x >= play_button.x && menu_cursor.x < play_button.x + play_button.width &&
                           menu_cursor.y >= play_button.y && menu_cursor.y < play_button.y + play_button.height);
        vg_draw_sprite(hover_play ? sp_btn_200x60_hover : sp_btn_200x60_normal, play_button.x, play_button.y);
        text_draw_string(386, play_button.y + 26, "PLAY", 0xFFFFFF);

        // 5. Draw Leaderboard Button
        bool hover_lb = (menu_cursor.x >= leaderboard_button.x && menu_cursor.x < leaderboard_button.x + leaderboard_button.width &&
                         menu_cursor.y >= leaderboard_button.y && menu_cursor.y < leaderboard_button.y + leaderboard_button.height);
        vg_draw_sprite(hover_lb ? sp_btn_200x60_hover : sp_btn_200x60_normal, leaderboard_button.x, leaderboard_button.y);
        text_draw_string(358, leaderboard_button.y + 26, "LEADERBOARD", 0xFFFFFF);

        // 6. Draw Exit Button
        bool hover_exit = (menu_cursor.x >= exit_button.x && menu_cursor.x < exit_button.x + exit_button.width &&
                           menu_cursor.y >= exit_button.y && menu_cursor.y < exit_button.y + exit_button.height);
        vg_draw_sprite(hover_exit ? sp_btn_200x60_hover : sp_btn_200x60_normal, exit_button.x, exit_button.y);
        text_draw_string(386, exit_button.y + 26, "EXIT", 0xFFFFFF);

        // 7. Draw Custom Cursor
        vg_draw_sprite(sp_cursor, menu_cursor.x - 8, menu_cursor.y - 8);
    } 
    else if (current_state == STATE_LEVEL_SELECT) {
        // 1. Draw Tiled Brick Background
        draw_tiled_background();

        // 2. Styled container with Gold border
        vg_draw_rectangle(206, 176, 388, 238, 0xD4AF37); // Gold Border
        vg_draw_rectangle(210, 180, 380, 230, 0x0A0A14); // Dark Background

        // 3. Header title
        text_draw_string_scaled(316, 95, "SELECT LEVEL", 0xD4AF37, 2);

        // 4. Draw Level 1 Button
        bool hover_l1 = (menu_cursor.x >= level1_button.x && menu_cursor.x < level1_button.x + level1_button.width &&
                         menu_cursor.y >= level1_button.y && menu_cursor.y < level1_button.y + level1_button.height);
        vg_draw_sprite(hover_l1 ? sp_btn_130x60_hover : sp_btn_130x60_normal, level1_button.x, level1_button.y);
        text_draw_string(level1_button.x + 41, 246, "LEVEL 1", 0xFFFFFF);

        // 5. Draw Level 2 Button
        bool hover_l2 = (menu_cursor.x >= level2_button.x && menu_cursor.x < level2_button.x + level2_button.width &&
                         menu_cursor.y >= level2_button.y && menu_cursor.y < level2_button.y + level2_button.height);
        vg_draw_sprite(hover_l2 ? sp_btn_130x60_hover : sp_btn_130x60_normal, level2_button.x, level2_button.y);
        text_draw_string(level2_button.x + 41, 246, "LEVEL 2", 0xFFFFFF);

        // 6. Draw Back Button
        bool hover_back = (menu_cursor.x >= back_button.x && menu_cursor.x < back_button.x + back_button.width &&
                           menu_cursor.y >= back_button.y && menu_cursor.y < back_button.y + back_button.height);
        vg_draw_sprite(hover_back ? sp_btn_200x60_hover : sp_btn_200x60_normal, back_button.x, back_button.y);
        text_draw_string(back_button.x + 86, 346, "BACK", 0xFFFFFF);

        // 7. Draw Custom Cursor
        vg_draw_sprite(sp_cursor, menu_cursor.x - 8, menu_cursor.y - 8);
    }
    else if (current_state == STATE_GAMEPLAY || current_state == STATE_PAUSE) {
        // Tiled Dungeon brick background (safely clipped at screen edges)
        if (sp_bg_brick != NULL) {
            uint32_t trans_color = xpm_transparency_color(XPM_8_8_8_8);
            for (int y = 0; y < SCREEN_HEIGHT; y += 64) {
                for (int x = 0; x < SCREEN_WIDTH; x += 64) {
                    if (x + 64 <= SCREEN_WIDTH && y + 64 <= SCREEN_HEIGHT) {
                        vg_draw_sprite(sp_bg_brick, x, y);
                    } else {
                        for (int i = 0; i < sp_bg_brick->height; i++) {
                            if (y + i >= SCREEN_HEIGHT) break;
                            for (int j = 0; j < sp_bg_brick->width; j++) {
                                if (x + j >= SCREEN_WIDTH) break;
                                uint32_t color = sp_bg_brick->map[i * sp_bg_brick->width + j];
                                if (color != trans_color) {
                                    vg_draw_pixel(x + j, y + i, color);
                                }
                            }
                        }
                    }
                }
            }
        }

        // Draw Background Torches/Lamps
        if (sp_bg_torch != NULL) {
            if (selected_level == 1) {
                vg_draw_sprite(sp_bg_torch, 150, 250);
                vg_draw_sprite(sp_bg_torch, 400, 150);
                vg_draw_sprite(sp_bg_torch, 650, 250);
            } else if (selected_level == 2) {
                vg_draw_sprite(sp_bg_torch, 100, 200);
                vg_draw_sprite(sp_bg_torch, 380, 180);
                vg_draw_sprite(sp_bg_torch, 650, 200);
            } else if (selected_level == 3) {
                vg_draw_sprite(sp_bg_torch, 160, 250);
                vg_draw_sprite(sp_bg_torch, 400, 150);
                vg_draw_sprite(sp_bg_torch, 640, 250);
            }
        }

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

            if (haz_sprite != NULL) {
                for (int x = hazards[i].bounds.x; x < hazards[i].bounds.x + hazards[i].bounds.width; x += 16) {
                    vg_draw_sprite(haz_sprite, x, hazards[i].bounds.y + hazards[i].bounds.height);
                }
            } else {
                uint32_t color = 0x00FF00; // Green for Acid
                if (hazards[i].type == HAZARD_LAVA) color = 0xFF0000;
                else if (hazards[i].type == HAZARD_WATER) color = 0x0000FF;
                vg_draw_rectangle(hazards[i].bounds.x, hazards[i].bounds.y, hazards[i].bounds.width, hazards[i].bounds.height, color);
            }
        }

        // 1.6. Draw Pressure Plates (Using unpressed/pressed XPM sprites)
        for (int i = 0; i < num_plates; i++) {
            Sprite *plate_sprite = plates[i].pressed ? sp_plate_pressed : sp_plate_unpressed;
            if (plate_sprite != NULL) {
                vg_draw_sprite(plate_sprite, plates[i].bounds.x, plates[i].bounds.y);
            } else {
                uint32_t color = plates[i].pressed ? 0x00FF00 : plates[i].color;
                vg_draw_rectangle(plates[i].bounds.x, plates[i].bounds.y, plates[i].bounds.width, plates[i].bounds.height, color);
            }
        }

        // 1.7. Draw Doors (Using 20x20 XPM block repeated vertically)
        for (int i = 0; i < num_doors; i++) {
            if (!doors[i].open) {
                if (sp_door_tile != NULL) {
                    for (int y = doors[i].bounds.y; y < doors[i].bounds.y + doors[i].bounds.height; y += 20) {
                        vg_draw_sprite(sp_door_tile, doors[i].bounds.x, y);
                    }
                } else {
                    vg_draw_rectangle(doors[i].bounds.x, doors[i].bounds.y, doors[i].bounds.width, doors[i].bounds.height, doors[i].color);
                }
            }
        }

        // 1.8. Draw Keys (Using red/blue key XPM sprites)
        for (int i = 0; i < num_keys; i++) {
            if (!keys[i].collected) {
                if (keys[i].color == 0xFFFF00) {
                    if (sp_key_red != NULL) {
                        vg_draw_sprite(sp_key_red, keys[i].x - 8, keys[i].y - 8);
                    } else {
                        vg_draw_circle(keys[i].x, keys[i].y, keys[i].radius, keys[i].color);
                    }
                } else {
                    if (sp_key_blue != NULL) {
                        vg_draw_sprite(sp_key_blue, keys[i].x - 8, keys[i].y - 8);
                    } else {
                        vg_draw_circle(keys[i].x, keys[i].y, keys[i].radius, keys[i].color);
                    }
                }
            }
        }

        // 2. Draw Exit Zone (Exit door)
        if (sp_exit_door != NULL) {
            vg_draw_sprite(sp_exit_door, exit_x, exit_y);
        } else {
            vg_draw_rectangle(exit_x, exit_y, exit_width, exit_height, 0xFFFF00);
        }

        // 3. Draw Players (Scaled by 2, Flipped based on movement direction, Grayscale on death)
        if (sp_watergirl != NULL) {
            vg_draw_sprite_scaled_flipped(sp_watergirl, p1.x - 16, p1.y - 16, 2, p1_facing_left, p1.dead);
        } else {
            vg_draw_circle(p1.x, p1.y, p1.radius, p1.color);
        }
        if (sp_fireboy != NULL) {
            vg_draw_sprite_scaled_flipped(sp_fireboy, p2.x - 16, p2.y - 16, 2, p2_facing_left, p2.dead);
        } else {
            vg_draw_circle(p2.x, p2.y, p2.radius, p2.color);
        }

        // 4. Draw Timer at Top Center
        int display_time = total_game_time + game_time_elapsed_secs;
        char time_str[16];
        sprintf(time_str, "TIME: %02d:%02d", display_time / 60, display_time % 60);
        vg_draw_rectangle(349, 7, 102, 24, 0xD4AF37); // Gold Border
        vg_draw_rectangle(350, 8, 100, 22, 0x1E120A); // Dark Wood/Charcoal Background
        text_draw_string(362, 15, time_str, 0xFFB300);

        // 5. Draw Death Panel in the center of the screen if any player died
        if (p1.dead || p2.dead) {
            // Draw centered Game Over Box with a red bevel border
            vg_draw_rectangle(196, 196, 408, 208, 0xD80000); // Red Outer Border
            vg_draw_rectangle(198, 198, 404, 204, 0x880000); // Dark Red Inner Border
            vg_draw_rectangle(200, 200, 400, 200, 0x0A0A14); // Dark Background

            text_draw_string_scaled(307, 230, "GAME OVER", 0xD80000, 3);
            text_draw_string(337, 290, "PRESS 'R' TO RETRY", 0xFFFFFF);
            text_draw_string(337, 330, "PRESS ESC TO PAUSE", 0xFFB300);
        }

        // Draw Pause Menu overlay if game is paused
        if (current_state == STATE_PAUSE) {
            // Draw Pause Box using the victory panel
            vg_draw_sprite(sp_victory_panel, 200, 150);

            text_draw_string_scaled(324, 175, "GAME PAUSED", 0xD4AF37, 2);

            // 1. Resume Button
            bool hover_resume = (menu_cursor.x >= pause_resume_button.x && menu_cursor.x < pause_resume_button.x + pause_resume_button.width &&
                                 menu_cursor.y >= pause_resume_button.y && menu_cursor.y < pause_resume_button.y + pause_resume_button.height);
            vg_draw_sprite(hover_resume ? sp_btn_200x50_hover : sp_btn_200x50_normal, pause_resume_button.x, pause_resume_button.y);
            text_draw_string(380, pause_resume_button.y + 21, "RESUME", 0xFFFFFF);

            // 2. Restart Button
            bool hover_restart = (menu_cursor.x >= pause_restart_button.x && menu_cursor.x < pause_restart_button.x + pause_restart_button.width &&
                                  menu_cursor.y >= pause_restart_button.y && menu_cursor.y < pause_restart_button.y + pause_restart_button.height);
            vg_draw_sprite(hover_restart ? sp_btn_200x50_hover : sp_btn_200x50_normal, pause_restart_button.x, pause_restart_button.y);
            text_draw_string(376, pause_restart_button.y + 21, "RESTART", 0xFFFFFF);

            // 3. Main Menu Button
            bool hover_menu = (menu_cursor.x >= pause_menu_button.x && menu_cursor.x < pause_menu_button.x + pause_menu_button.width &&
                               menu_cursor.y >= pause_menu_button.y && menu_cursor.y < pause_menu_button.y + pause_menu_button.height);
            vg_draw_sprite(hover_menu ? sp_btn_200x50_hover : sp_btn_200x50_normal, pause_menu_button.x, pause_menu_button.y);
            text_draw_string(369, pause_menu_button.y + 21, "MAIN MENU", 0xFFFFFF);

            // Draw Custom Cursor on top of pause overlay
            vg_draw_sprite(sp_cursor, menu_cursor.x - 8, menu_cursor.y - 8);
        }
    } 
    else if (current_state == STATE_GAME_OVER) {
        // Draw Game Over Screen using victory panel
        vg_draw_sprite(sp_victory_panel, 200, 150);

        text_draw_string_scaled(318, 170, "VICTORY!", 0xD4AF37, 3);

        char final_time_str[32];
        sprintf(final_time_str, "FINAL TIME: %02d:%02d", total_game_time / 60, total_game_time % 60);
        text_draw_string(341, 215, final_time_str, 0xFFB300);

        if (full_campaign_run) {
            text_draw_string(348, 245, "COMPLETED GAME!", 0xD4AF37);
            text_draw_string(344, 280, "ENTER YOUR NAME:", 0xFFFFFF);

            char name_display[32];
            if (player_name_len == 0) {
                strcpy(name_display, "________");
            } else {
                strcpy(name_display, player_name);
            }
            text_draw_string_scaled(345, 310, name_display, 0xFFB300, 2);

            text_draw_string(334, 365, "PRESS ENTER TO SAVE", 0xFFB300);
        } else {
            text_draw_string(337, 255, "COMPLETED LEVEL 2!", 0xD4AF37);
            
            // Draw a central Victory Box XPM
            bool hover_victory = (menu_cursor.x >= 350 && menu_cursor.x < 450 &&
                                  menu_cursor.y >= 290 && menu_cursor.y < 350);
            vg_draw_sprite(hover_victory ? sp_btn_100x60_hover : sp_btn_100x60_normal, 350, 290);
            text_draw_string(386, 316, "MENU", 0xFFFFFF);

            text_draw_string(334, 370, "PRESS ENTER TO MENU", 0xFFB300);
        }

        // Draw Custom Cursor in game over screen
        vg_draw_sprite(sp_cursor, menu_cursor.x - 8, menu_cursor.y - 8);
    }
    else if (current_state == STATE_LEVEL_COMPLETE) {
        // Draw Level Complete Screen using victory panel
        vg_draw_sprite(sp_victory_panel, 200, 150);

        text_draw_string_scaled(289, 175, "LEVEL COMPLETED!", 0xD4AF37, 2);

        // Next Level Button
        bool hover_next = (menu_cursor.x >= next_level_button.x && menu_cursor.x < next_level_button.x + next_level_button.width &&
                           menu_cursor.y >= next_level_button.y && menu_cursor.y < next_level_button.y + next_level_button.height);
        vg_draw_sprite(hover_next ? sp_btn_200x50_hover : sp_btn_200x50_normal, next_level_button.x, next_level_button.y);
        text_draw_string(365, next_level_button.y + 21, "NEXT LEVEL", 0xFFFFFF);

        // Main Menu Button
        bool hover_menu = (menu_cursor.x >= lc_menu_button.x && menu_cursor.x < lc_menu_button.x + lc_menu_button.width &&
                           menu_cursor.y >= lc_menu_button.y && menu_cursor.y < lc_menu_button.y + lc_menu_button.height);
        vg_draw_sprite(hover_menu ? sp_btn_200x50_hover : sp_btn_200x50_normal, lc_menu_button.x, lc_menu_button.y);
        text_draw_string(369, lc_menu_button.y + 21, "MAIN MENU", 0xFFFFFF);

        // Draw Custom Cursor
        vg_draw_sprite(sp_cursor, menu_cursor.x - 8, menu_cursor.y - 8);
    }
    else if (current_state == STATE_LEADERBOARD) {
        // 1. Draw Tiled Brick Background
        if (sp_bg_brick != NULL) {
            uint32_t trans_color = xpm_transparency_color(XPM_8_8_8_8);
            for (int y = 0; y < SCREEN_HEIGHT; y += 64) {
                for (int x = 0; x < SCREEN_WIDTH; x += 64) {
                    if (x + 64 <= SCREEN_WIDTH && y + 64 <= SCREEN_HEIGHT) {
                        vg_draw_sprite(sp_bg_brick, x, y);
                    } else {
                        for (int i = 0; i < sp_bg_brick->height; i++) {
                            if (y + i >= SCREEN_HEIGHT) break;
                            for (int j = 0; j < sp_bg_brick->width; j++) {
                                if (x + j >= SCREEN_WIDTH) break;
                                uint32_t color = sp_bg_brick->map[i * sp_bg_brick->width + j];
                                if (color != trans_color) {
                                    vg_draw_pixel(x + j, y + i, color);
                                }
                            }
                        }
                    }
                }
            }
        }

        // 2. Styled container with Gold border
        vg_draw_rectangle(116, 56, 568, 488, 0xD4AF37); // Gold Border
        vg_draw_rectangle(120, 60, 560, 480, 0x0A0A14); // Dark Background

        // 3. Header title
        text_draw_string_scaled(225, 80, "LEADERBOARD / HIGH SCORES", 0xD4AF37, 2);
        
        // 4. Columns and divider line
        text_draw_string(180, 130, "RANK", 0xFFB300);
        text_draw_string(270, 130, "NAME", 0xFFB300);
        text_draw_string(390, 130, "TIME", 0xFFB300);
        text_draw_string(500, 130, "DATE / TIME", 0xFFB300);
        
        vg_draw_rectangle(140, 155, 520, 3, 0xD4AF37); // Gold Divider Line

        // 5. Entries list
        for (int i = 0; i < num_leaderboard_entries; i++) {
            uint32_t color = 0xFFFFFF; // Default White
            if (i == 0) color = 0xFFD700;      // Gold for 1st
            else if (i == 1) color = 0xC0C0C0; // Silver for 2nd
            else if (i == 2) color = 0xCD7F32; // Bronze for 3rd

            char rank_str[8];
            sprintf(rank_str, "#%d", i + 1);
            text_draw_string(180, 180 + i * 50, rank_str, color);

            text_draw_string(270, 180 + i * 50, leaderboard_cache[i].name, color);

            char time_str[16];
            sprintf(time_str, "%02d:%02d", leaderboard_cache[i].time_secs / 60, leaderboard_cache[i].time_secs % 60);
            text_draw_string(390, 180 + i * 50, time_str, color);

            char date_str[32];
            sprintf(date_str, "%02d/%02d/20%02d  %02d:%02d", 
                    leaderboard_cache[i].day, 
                    leaderboard_cache[i].month, 
                    leaderboard_cache[i].year, 
                    leaderboard_cache[i].hour, 
                    leaderboard_cache[i].min);
            text_draw_string(500, 180 + i * 50, date_str, color);
        }

        // 6. Back Button
        bool hover_back = (menu_cursor.x >= lb_back_button.x && menu_cursor.x < lb_back_button.x + lb_back_button.width &&
                           menu_cursor.y >= lb_back_button.y && menu_cursor.y < lb_back_button.y + lb_back_button.height);
        vg_draw_sprite(hover_back ? sp_btn_200x60_hover : sp_btn_200x60_normal, lb_back_button.x, lb_back_button.y);
        text_draw_string(386, lb_back_button.y + 26, "BACK", 0xFFFFFF);

        // 7. Draw Custom Cursor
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
