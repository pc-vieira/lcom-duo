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

static AABB levels[10];
static int num_levels = 4;

static PressurePlate plates[5];
static int num_plates = 2;

static Door doors[5];
static int num_doors = 2;

static Key keys[5];
static int num_keys = 2;

static Hazard hazards[5];
static int num_hazards = 3;

static int p1_start_x = 40;
static int p2_start_x = 100;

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

    // Reset base static walls/bounds for all levels
    // Floor
    levels[0].x = 0;
    levels[0].y = 500;
    levels[0].width = 800;
    levels[0].height = 100;

    // Left invisible Wall
    levels[1].x = -50;
    levels[1].y = 0;
    levels[1].width = 50;
    levels[1].height = 600;

    // Right invisible Wall
    levels[2].x = 800;
    levels[2].y = 0;
    levels[2].width = 50;
    levels[2].height = 600;

    if (level_num == 1) {
        // Level 1: The original cooperative layout
        p1_start_x = 40;
        p2_start_x = 100;

        // Platform 0
        levels[3].x = 300;
        levels[3].y = 350;
        levels[3].width = 200;
        levels[3].height = 50;
        num_levels = 4;

        num_plates = 2;
        // Plate 0
        plates[0].bounds.x = 130;
        plates[0].bounds.y = 490;
        plates[0].bounds.width = 30;
        plates[0].bounds.height = 10;
        plates[0].color = 0xFFA500; // Orange

        // Plate 1
        plates[1].bounds.x = 385;
        plates[1].bounds.y = 340;
        plates[1].bounds.width = 30;
        plates[1].bounds.height = 10;
        plates[1].color = 0xFFA500; // Orange

        num_doors = 2;
        // Door 0
        doors[0].bounds.x = 270;
        doors[0].bounds.y = 380;
        doors[0].bounds.width = 20;
        doors[0].bounds.height = 120;
        doors[0].color = 0x8B4513; // SaddleBrown
        doors[0].trigger_plate_idx = 0;

        // Door 1
        doors[1].bounds.x = 700;
        doors[1].bounds.y = 420;
        doors[1].bounds.width = 20;
        doors[1].bounds.height = 80;
        doors[1].color = 0x8B4513; // SaddleBrown
        doors[1].trigger_plate_idx = 1;

        num_keys = 2;
        // Key 0 (Yellow key)
        keys[0].x = 340;
        keys[0].y = 320;
        keys[0].radius = 10;
        keys[0].color = 0xFFFF00; // Yellow

        // Key 1 (Blue key)
        keys[1].x = 460;
        keys[1].y = 320;
        keys[1].radius = 10;
        keys[1].color = 0x00FFFF; // Cyan

        num_hazards = 3;
        // Lava
        hazards[0].bounds.x = 180;
        hazards[0].bounds.y = 490;
        hazards[0].bounds.width = 65;
        hazards[0].bounds.height = 10;
        hazards[0].type = HAZARD_LAVA;

        // Acid
        hazards[1].bounds.x = 320;
        hazards[1].bounds.y = 490;
        hazards[1].bounds.width = 65;
        hazards[1].bounds.height = 10;
        hazards[1].type = HAZARD_ACID;

        // Water
        hazards[2].bounds.x = 520;
        hazards[2].bounds.y = 490;
        hazards[2].bounds.width = 65;
        hazards[2].bounds.height = 10;
        hazards[2].type = HAZARD_WATER;

    } else if (level_num == 2) {
        // Level 2: Double platform / split hazard
        p1_start_x = 40;
        p2_start_x = 100;

        // Platform 0
        levels[3].x = 200;
        levels[3].y = 380;
        levels[3].width = 150;
        levels[3].height = 30;

        // Platform 1
        levels[4].x = 450;
        levels[4].y = 380;
        levels[4].width = 150;
        levels[4].height = 30;
        num_levels = 5;

        num_plates = 2;
        // Plate 0
        plates[0].bounds.x = 260;
        plates[0].bounds.y = 370;
        plates[0].bounds.width = 30;
        plates[0].bounds.height = 10;
        plates[0].color = 0xFFA500; // Orange

        // Plate 1
        plates[1].bounds.x = 510;
        plates[1].bounds.y = 370;
        plates[1].bounds.width = 30;
        plates[1].bounds.height = 10;
        plates[1].color = 0xFFA500; // Orange

        num_doors = 2;
        // Door 0: Blocks center
        doors[0].bounds.x = 400;
        doors[0].bounds.y = 380;
        doors[0].bounds.width = 20;
        doors[0].bounds.height = 120;
        doors[0].color = 0x8B4513; // SaddleBrown
        doors[0].trigger_plate_idx = 0;

        // Door 1: Blocks exit
        doors[1].bounds.x = 700;
        doors[1].bounds.y = 420;
        doors[1].bounds.width = 20;
        doors[1].bounds.height = 80;
        doors[1].color = 0x8B4513; // SaddleBrown
        doors[1].trigger_plate_idx = 1;

        num_keys = 2;
        // Key 0 (Yellow key)
        keys[0].x = 220;
        keys[0].y = 330;
        keys[0].radius = 10;
        keys[0].color = 0xFFFF00;

        // Key 1 (Blue key)
        keys[1].x = 570;
        keys[1].y = 330;
        keys[1].radius = 10;
        keys[1].color = 0x00FFFF;

        num_hazards = 2;
        // Water
        hazards[0].bounds.x = 200;
        hazards[0].bounds.y = 490;
        hazards[0].bounds.width = 80;
        hazards[0].bounds.height = 10;
        hazards[0].type = HAZARD_WATER;

        // Lava
        hazards[1].bounds.x = 520;
        hazards[1].bounds.y = 490;
        hazards[1].bounds.width = 80;
        hazards[1].bounds.height = 10;
        hazards[1].type = HAZARD_LAVA;

    } else if (level_num == 3) {
        // Level 3: Floor is acid parkour
        p1_start_x = 35;
        p2_start_x = 65;

        // Platform 0
        levels[3].x = 100;
        levels[3].y = 400;
        levels[3].width = 120;
        levels[3].height = 30;

        // Platform 1
        levels[4].x = 300;
        levels[4].y = 320;
        levels[4].width = 200;
        levels[4].height = 30;

        // Platform 2
        levels[5].x = 580;
        levels[5].y = 400;
        levels[5].width = 120;
        levels[5].height = 30;
        num_levels = 6;

        num_plates = 1;
        // Plate 0
        plates[0].bounds.x = 150;
        plates[0].bounds.y = 390;
        plates[0].bounds.width = 30;
        plates[0].bounds.height = 10;
        plates[0].color = 0xFFA500; // Orange

        num_doors = 2;
        // Door 0: Blocks top platform
        doors[0].bounds.x = 390;
        doors[0].bounds.y = 100;
        doors[0].bounds.width = 20;
        doors[0].bounds.height = 220;
        doors[0].color = 0x8B4513; // SaddleBrown
        doors[0].trigger_plate_idx = 0;

        // Door 1: Blocks exit
        doors[1].bounds.x = 700;
        doors[1].bounds.y = 420;
        doors[1].bounds.width = 20;
        doors[1].bounds.height = 80;
        doors[1].color = 0x8B4513; // SaddleBrown
        doors[1].trigger_plate_idx = -1; // Triggered by keys (-1)

        num_keys = 2;
        // Key 0 (Yellow key)
        keys[0].x = 350;
        keys[0].y = 270;
        keys[0].radius = 10;
        keys[0].color = 0xFFFF00;

        // Key 1 (Blue key)
        keys[1].x = 450;
        keys[1].y = 270;
        keys[1].radius = 10;
        keys[1].color = 0x00FFFF;

        num_hazards = 1;
        // Acid pool covering the entire middle floor!
        hazards[0].bounds.x = 220;
        hazards[0].bounds.y = 490;
        hazards[0].bounds.width = 360;
        hazards[0].bounds.height = 10;
        hazards[0].type = HAZARD_ACID;
    }

    // Call reset to apply spawns and state flags for the loaded level
    reset_current_level();
}

void reset_current_level() {
    p1.x = p1_start_x;
    p1.y = 100;
    p1.vx = 0;
    p1.vy = 0;
    p1.dead = false;

    p2.x = p2_start_x;
    p2.y = 100;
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

        // Win/Level Complete condition: both players reach the exit zone, not dead, and all keys collected
        if (!p1.dead && !p2.dead && p1.x + p1.radius >= 770 && p2.x + p2.radius >= 770) {
            bool all_keys_collected = true;
            for (int i = 0; i < num_keys; i++) {
                if (!keys[i].collected) {
                    all_keys_collected = false;
                    break;
                }
            }

            if (all_keys_collected) {
                if (selected_level < 3) {
                    current_state = STATE_LEVEL_COMPLETE;
                } else {
                    current_state = STATE_GAME_OVER;
                }
            }
        }
    }
}

void update_game_state_mouse(struct packet *pp) {
    if (current_state == STATE_MENU || current_state == STATE_LEVEL_SELECT || current_state == STATE_GAME_OVER || current_state == STATE_LEVEL_COMPLETE || current_state == STATE_PAUSE) {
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
                load_level(1);
                current_state = STATE_GAMEPLAY;
            }
            // Check if Level 2 is clicked
            else if (menu_cursor.x >= level2_button.x && menu_cursor.x < level2_button.x + level2_button.width &&
                     menu_cursor.y >= level2_button.y && menu_cursor.y < level2_button.y + level2_button.height) {
                load_level(2);
                current_state = STATE_GAMEPLAY;
            }
            // Check if Level 3 is clicked
            else if (menu_cursor.x >= level3_button.x && menu_cursor.x < level3_button.x + level3_button.width &&
                     menu_cursor.y >= level3_button.y && menu_cursor.y < level3_button.y + level3_button.height) {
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
        // Click on victory button (gold box: x=350, y=270, w=100, h=60) returns to menu
        if (pp->lb) {
            if (menu_cursor.x >= 350 && menu_cursor.x < 450 &&
                menu_cursor.y >= 270 && menu_cursor.y < 330) {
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
        for (int y = levels[0].y - 80; y < levels[0].y; y += 16) {
            for (int x = 768; x < 800; x += 16) {
                vg_draw_sprite(sp_exit_door, x, y);
            }
        }

        // 3. Draw Players (Scaled by 2)
        vg_draw_sprite_scaled(sp_fireboy, p1.x - 16, p1.y - 16, 2);
        vg_draw_sprite_scaled(sp_watergirl, p2.x - 16, p2.y - 16, 2);

        // 4. Draw Death Banner if any player died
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
    else if (current_state == STATE_LEVEL_COMPLETE) {
        // Draw Level Complete Screen (Gray container box)
        vg_draw_rectangle(180, 150, 440, 300, 0x333333); // Container Box

        text_draw_string(352, 200, "LEVEL COMPLETED!", 0x00FF00);

        // Next Level Button
        bool hover_next = (menu_cursor.x >= next_level_button.x && menu_cursor.x < next_level_button.x + next_level_button.width &&
                           menu_cursor.y >= next_level_button.y && menu_cursor.y < next_level_button.y + next_level_button.height);
        vg_draw_rectangle(next_level_button.x, next_level_button.y, next_level_button.width, next_level_button.height,
                          hover_next ? next_level_button.hover_color : next_level_button.base_color);
        text_draw_string(265, 321, "NEXT LEVEL", 0xFFFFFF);

        // Main Menu Button
        bool hover_menu = (menu_cursor.x >= lc_menu_button.x && menu_cursor.x < lc_menu_button.x + lc_menu_button.width &&
                           menu_cursor.y >= lc_menu_button.y && menu_cursor.y < lc_menu_button.y + lc_menu_button.height);
        vg_draw_rectangle(lc_menu_button.x, lc_menu_button.y, lc_menu_button.width, lc_menu_button.height,
                          hover_menu ? lc_menu_button.hover_color : lc_menu_button.base_color);
        text_draw_string(478, 321, "MAIN MENU", 0xFFFFFF);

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
