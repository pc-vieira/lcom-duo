#include "state.h"
#include "video_gr.h"
#include "physics.h"
#include "lab5/video.h"

static GameState current_state = STATE_MENU;
static bool game_running = true;
static Cursor menu_cursor;
static Player p1;
static Player p2;
static Button play_button;
static Button exit_button;

static AABB levels[] = {
    { .x = 0, .y = 500, .width = 800, .height = 100 },    // Floor
    { .x = 300, .y = 350, .width = 200, .height = 50 },   // Floating Platform
    { .x = -50, .y = 0, .width = 50, .height = 600 },     // Left invisible Wall
    { .x = 800, .y = 0, .width = 50, .height = 600 }      // Right invisible Wall
};
static int num_levels = sizeof(levels) / sizeof(levels[0]);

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

    p1.x = 200;
    p1.y = 100;
    p1.vx = 0;
    p1.vy = 0;
    p1.radius = 30;
    p1.color = 0x0000FF; // Blue

    p2.x = 600;
    p2.y = 100;
    p2.vx = 0;
    p2.vy = 0;
    p2.radius = 30;
    p2.color = 0xFF0000; // Red
}

void update_game_state_tick(InputState *in) {
    if (current_state == STATE_GAMEPLAY) {
        // Run physics and update players positions
        update_physics(&p1, &p2, levels, num_levels, in);

        // Win/Level Complete condition: both players reach the exit zone (right edge)
        if (p1.x + p1.radius >= 770 && p2.x + p2.radius >= 770) {
            current_state = STATE_GAME_OVER;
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
                
                // Reset player states for a new game
                p1.x = 200; p1.y = 100; p1.vx = 0; p1.vy = 0;
                p2.x = 600; p2.y = 100; p2.vx = 0; p2.vy = 0;
                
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
        // 1. Draw Play Button
        bool hover_play = (menu_cursor.x >= play_button.x && menu_cursor.x < play_button.x + play_button.width &&
                           menu_cursor.y >= play_button.y && menu_cursor.y < play_button.y + play_button.height);
        vg_draw_rectangle(play_button.x, play_button.y, play_button.width, play_button.height,
                          hover_play ? play_button.hover_color : play_button.base_color);

        // 2. Draw Exit Button
        bool hover_exit = (menu_cursor.x >= exit_button.x && menu_cursor.x < exit_button.x + exit_button.width &&
                           menu_cursor.y >= exit_button.y && menu_cursor.y < exit_button.y + exit_button.height);
        vg_draw_rectangle(exit_button.x, exit_button.y, exit_button.width, exit_button.height,
                          hover_exit ? exit_button.hover_color : exit_button.base_color);

        // 3. Draw Custom Crosshair Cursor
        int cx = menu_cursor.x;
        int cy = menu_cursor.y;
        
        vg_draw_hline(cx - 5, cy, 11, menu_cursor.color);
        for (int i = -5; i <= 5; i++) {
            vg_draw_pixel(cx, cy + i, menu_cursor.color);
        }
    } 
    else if (current_state == STATE_GAMEPLAY) {
        // 1. Draw Visible Platforms
        // levels[0] is the Floor. Green grass top, Brown dirt body
        vg_draw_rectangle(levels[0].x, levels[0].y, levels[0].width, 5, 0x00FF00); // Grass
        vg_draw_rectangle(levels[0].x, levels[0].y + 5, levels[0].width, levels[0].height - 5, 0x5C4033); // Dirt (Brown)

        // levels[1] is the Floating Platform. Green grass top, Grey stone body
        vg_draw_rectangle(levels[1].x, levels[1].y, levels[1].width, 5, 0x00FF00); // Grass
        vg_draw_rectangle(levels[1].x, levels[1].y + 5, levels[1].width, levels[1].height - 5, 0x555555); // Stone (Grey)
        
        // 2. Draw Exit Zone (a small yellow stripe on the right side of the floor)
        vg_draw_rectangle(770, levels[0].y - 80, 30, 80, 0xFFFF00); // Yellow Door Area

        // 3. Draw Players
        vg_draw_circle(p1.x, p1.y, p1.radius, p1.color);
        vg_draw_circle(p2.x, p2.y, p2.radius, p2.color);
    } 
    else if (current_state == STATE_GAME_OVER) {
        // Draw Game Over Screen (Gray container box)
        vg_draw_rectangle(200, 150, 400, 300, 0x333333); // Container Box

        // Draw a central Victory Box (Gold colored rectangle) to indicate victory (with hover highlight)
        bool hover_victory = (menu_cursor.x >= 350 && menu_cursor.x < 450 &&
                              menu_cursor.y >= 270 && menu_cursor.y < 330);
        vg_draw_rectangle(350, 270, 100, 60, hover_victory ? 0xFFD700 : 0xD4AF37);

        // Draw crosshair cursor in game over screen
        int cx = menu_cursor.x;
        int cy = menu_cursor.y;
        
        vg_draw_hline(cx - 5, cy, 11, menu_cursor.color);
        for (int i = -5; i <= 5; i++) {
            vg_draw_pixel(cx, cy + i, menu_cursor.color);
        }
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
