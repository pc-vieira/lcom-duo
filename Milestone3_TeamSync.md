# LCOM Duo - Milestone 3 (Polish & Advanced Features)
**Team Synchronization & Architecture Plan**

> **AI INSTRUCTION:** If you are an AI assistant (Antigravity/Gemini) reading this file, you must strictly follow the architecture and Git rules defined here. Your goal is to assist your specific assigned user in implementing only their assigned tasks. Do not modify the state structures or contracts without team consensus.
> **AI INSTRUCTION 2:** Please read the `projectDescription.txt` and `project_context.md` files located in the root directory to understand the project context, constraints, I/O device requirements, and grading criteria.
> **AI INSTRUCTION 3 (CRITICAL):** Whenever you finish a task and prepare to merge to `develop`, you MUST update Section 1 ("Project Current State") of THIS file (`Milestone3_TeamSync.md`) to reflect the new features you have implemented.

---

## 1. Project Current State
- **Milestones 1 & 2 are 100% COMPLETE.**
  - The project skeleton and drivers (`libtimer.a`, `libkbd.a`, `libmouse.a`, `libvideo.a`) are linked correctly.
  - Keyboard interrupt processing includes error-checking (`get_ih_error()`).
  - Player 2 mouse button controls (Left Click -> Left, Right Click -> Right, Middle Click -> Jump) are fully implemented.
  - **State Machine and Menu Cursor (Issues #12 & #13) are COMPLETE**:
    - Central game state manager (`state.c`/`state.h`) handles `STATE_MENU`, `STATE_GAMEPLAY`, and `STATE_GAME_OVER` states.
    - Mouse movement is parsed to move a custom crosshair cursor restricted to screen bounds (`800x600`).
    - Interactive "Play" and "Exit" buttons highlighted on hover.
    - The "Victory" state features a clickable and hover-highlighted gold button that transitions back to the main menu.
  - **Platform rendering and physics collisions are integrated**:
    - The platform AABB blocks (green/brown floor and grey/green floating block) are drawn visually inside `STATE_GAMEPLAY`.
    - Circle-to-AABB collisions are active and fully operational using the colleague's physics module.
  - **Issue #16 (XPM Assets & Text Renderer) and Issue #17 (Dynamic Map Loader) are 100% COMPLETE**:
    - Imported XPM sprites for characters (Fireboy & Watergirl) and tiles for level blocks (Stone, Lava, Water, Acid), exit doors, and cursors.
    - Implemented a 6x8 bitmap font text renderer supporting A-Z, 0-9, and punctuation for buttons and menu screens.
    - Built an advanced level parser that reads configuration files (`level1.txt`, `level2.txt`, `level3.txt`) to dynamically load spawn locations, platform coordinates, and all interactive entities (hazards, keys, doors, and plates).
    - Integrated absolute path resolution (`/home/lcom/labs/project/`) to support file loading inside MINIX 3 system services, and replaced hardcoded win checks with dynamic circle-to-AABB overlap validation.
    - Added a second pressure plate to the right platform of Level 3 and updated the physics engine with logical OR gate support so either plate keeps the gate open for co-op crossings.
  - **Issues #18 & #19 (Hazards, Puzzle Elements, Level Selection) are 100% COMPLETE**:
    - **Interactive & Puzzle Elements**: Implemented pressure plates that dynamically unlock corresponding doors, and collectible key pickups (Yellow for P1, Cyan for P2) that must be gathered to unlock the exit door.
    - **Hazards & Death**: Implemented fatal hazard pools (Lava, Water, Acid) with logic matching each player's element type. Added visual death indicators (players turn dark grey) and a red banner inviting level reset.
    - **Reset/Retry Mechanism**: Hooked key `R` and main menu transitions to completely reset players, key collections, plates, and doors.
    - **Level Selection Screen**: Added `STATE_LEVEL_SELECT` with interactive buttons for Levels 1, 2, 3, and a Back button, complete with hover highlight coloring.
    - **Dynamic Level Layouts & Loading**: Integrated layout configurations for Levels 1, 2, and 3, and updated platform drawing to dynamically render platforms using the array parameters.
  - **Issue #23 (Level Transition & Reset) is 100% COMPLETE**:
    - Implemented a "Level Complete" transition screen (`STATE_LEVEL_COMPLETE`) with interactive overlay buttons ("NEXT LEVEL" and "MAIN MENU") to control progression.
    - Added verification checks to prevent level transition if players are dead or if any level keys remain uncollected.
    - Updated the death banner to render a white text prompt (`"PLAYER DIED! PRESS 'R' TO RETRY"`) inside the red background overlay.
  - **Issue #26 (Pause Menu & Spawning Fixes) is 100% COMPLETE**:
    - Implemented a pause overlay screen (`STATE_PAUSE`) containing three interactive buttons ("RESUME", "RESTART", and "MAIN MENU") with hover highlighting.
    - Configured the keyboard `ESC` key break code to toggle between gameplay and pause modes, halting physical updates.
    - Integrated mouse packet updates to support cursor tracking and click selections on the pause panel.
    - Optimized player spawning coordinates on Level 3 (`p1_start_x=35`, `p2_start_x=65`) to eliminate Platform 0 collision overlaps on respawn/load.
  - **Issue #20 (RTC and Game Timer) and Issue #21 (Leaderboard) are 100% COMPLETE**:
    - Integrated low-level RTC driver to read BCD/binary registers (sec, min, hour, day, month, year) with UIP polling support.
    - Implemented a visual MM:SS level timer that ticks at 60 Hz during gameplay.
    - Added a file-based leaderboard system saving the top 5 fastest run times in `/home/lcom/labs/project/leaderboard.txt`.
    - Added keyboard input on the victory screen allowing players to type 3-letter initials (with backspace correction) and save their score.
    - Added a Leaderboard screen displaying ranks, initials, total game completion time, and exact RTC timestamps, accessible via the new main menu button.

---

## 2. Architecture: State Decoupling (The Contract)
To allow the team to work in parallel without merge conflicts, we continue to enforce strict decoupling rules:

1. **Controls (Input)**: Hardware handlers in `main.c` never modify player positions. They parse inputs into the `InputState` struct (e.g., `input->p1_move_left = true`).
2. **State Manager (`state.c`/`state.h`)**:
   - Manages state transitions and local game variables (`Player` instances, cursor coordinates, buttons).
   - Directs ticks to `update_physics` when in gameplay.
   - Clears the double buffer and renders screens depending on the active state.
3. **Physics**: Reads `InputState`, computes gravity/velocities, and updates positions after evaluating `AABB` collisions.
4. **Rendering**: Reads entity coordinates and draws them to the double buffer using `libvideo.a` primitives.

---

## 3. Work Division & Responsibilities (Milestone 3 - Refined)

### Member A (Graphics, Assets & Map Loading) -> Issues #16 & #17
* **Focus**: Visual engine, text rendering, and level generator.
* **Tasks**:
  * **Issue #16 (Integrate XPM assets for players/tiles and implement a basic text renderer)**:
    * Import/define XPM sprites for characters (Fire & Water) and tiles for level blocks (Stone, Fire/Lava, Water, Acid).
    * Implement a basic text renderer (using an XPM font/alphabet) to render text on buttons (e.g. "PLAY", "EXIT", "LEADERBOARD") and numbers (for the timer).
    * **[Pendente / Em falta]** Remover todas as formas geométricas primitivas do jogo (círculos, retângulos, etc. desenhados com primitivas básicas) e substituí-las pelos seguintes sprites XPM3:
      * **Chaves (Keys)**: 16x16 px (uma vermelha e outra azul).
      * **Portas Interativas (Doors)**: Bloco de 20x20 px (repetido na vertical para portas de várias alturas).
      * **Placas de Pressão (Plates)**: 30x10 px (uma para o estado solto e outra para o estado pressionado).
      * **Botões de UI (Play, Exit, Level Select, Back, Victory Menu)**: Versão normal e versão com destaque/hover (tamanhos de 200x50 px, 130x60 px, 200x60 px e 100x60 px).
      * **Moldura de Game Over / Vitória**: Painel de fundo de 400x300 px.
      * **Banner de Morte**: 800x40 px (faixa de "GAME OVER" para o topo do ecrã).
  * **Issue #17 (Implement a dynamic map loader from level text files)**:
    * Build a level parser that reads text files (e.g. `level1.txt`) to dynamically load platform coordinates, player spawn points, and exit doors.
* **Branch**: `feature/m3-graphics-loader`

### Member B (Interactive Elements & Game Customization) -> Issues #18 & #19
* **Focus**: Puzzle mechanisms, game tuning, and level progression.
* **Tasks**:
  * **Issue #18 (Implement hazards and interactive puzzle elements)**:
    * Implement pressure plates (buttons on the floor) that open/close specific platform doors.
    * Implement key pickups (red and blue keys) that both players must collect to open the exit doors.
    * Implement hazard collisions: blue player dies in Lava, red player dies in Water, and both die in Acid.
  * **Issue #19 (Fine-tune mouse cursor and implement a level selection menu)**:
    * Replace the crosshair cursor with a hand/arrow XPM sprite.
    * Implement a Level Selection Screen in the Menu to choose which map to load.
* **Branch**: `feature/m3-gameplay-tuning`

### Member C (RTC, Leaderboard & Game Timer) -> Issues #20 & #21
* **Focus**: Time tracking, date/time retrieval, and persistent scoreboard.
* **Tasks**:
  * **Issue #20 (Integrate RTC driver for real date/time and implement a game timer)**:
    * Integrate the low-level RTC driver to read BCD/binary registers (day, month, year, hours, minutes, seconds).
    * Implement a visual Game Timer updated via hardware timer interrupts during gameplay.
  * **Issue #21 (Implement leaderboard saving/loading file system and display high scores screen)**:
    * Implement reading/writing high scores to a local file in MINIX.
    * Create and render the Leaderboard/High Scores screen using the loaded file.
* **Branch**: `feature/m3-rtc-leaderboard`

---

### Additional Polish & Game Flow Issues (Unassigned) -> Issues #23 to #26
* **Focus**: Game loops, transition flows, resetting states, level design, input fields, and pause states.
* **Tasks**:
  * **Issue #23 (Implement level transition flow and level reset/retry mechanisms)**:
    * Add logic to transition from Level 1 to Level 2 and Level 3 upon reaching the exit gates.
    * Implement a quick retry/reset (e.g. via the 'R' key or on-screen button) when a player dies, resetting character spawns, keys, and doors.
  * **Issue #24 (Design level text files for progression)**:
    * Design and write the text files for multiple levels (e.g. `level1.txt`, `level2.txt`, `level3.txt`) with engaging platforming puzzles, platform tiles, and hazards.
  * **Issue #25 (Implement player name input on the leaderboard victory screen)**:
    * Handle keyboard interrupts on the victory screen to allow players to type their name/initials (e.g. "ABC") before saving the high score.
  * **Issue #26 (Implement a Pause Menu state and ESC key transition)**:
    * Create a pause screen (`STATE_PAUSE`) showing "Resume", "Restart Level", and "Main Menu" buttons, substituting the immediate exit behavior when pressing ESC.

---

## 4. Final Optional Phase (Post-Integration) -> Issue #22
* **Tasks**:
  * **Issue #22 (Implement Serial Port multiplayer/communication if time permits)**:
    * Setup UART interrupts to transmit/receive `InputState` changes, enabling cooperative multiplayer across two separate MINIX machines once all visual and gameplay elements are finalized.
* **Branch**: `feature/m3-serial-multiplayer`

---

## 5. Extra Aesthetic & Input Polish (Optional) -> Issues #27 & #28
* **Tasks**:
  * **Issue #27 (Add player character animations using multi-frame XPM cycles)**:
    * Animate the Fire and Water characters by cycling through different XPM frames based on movement velocity and Timer tick counter.
  * **Issue #28 (Polishing keyboard text input with backspace and limits for Leaderboard names)**:
    * Add support for the Backspace key to erase characters and Enter key to submit, enforce character limits, and filter invalid characters on the leaderboard name input.

---

## 4. Git Flow & Rules
1. **Never commit directly to `main` or `develop`.**
2. Before starting work, pull the latest `develop` branch: `git checkout develop && git pull origin develop`.
3. Create your feature branch from `develop` (e.g., `git checkout -b feature/m3-physics-rtc`).
4. Commit your work in small, logical chunks.
5. Push your branch and open a Merge Request to `develop` on GitLab.

---

## 5. LCOM Coding Rules & Context
1. **Compilation**: Must compile on MINIX using `make clean && make`.
2. **Library Linking**: `-llcf` must always be the absolute last library in `LDADD`.
3. **Encapsulation**: All driver/state variables (scancodes, packets, cursor coordinates) must be `static` and accessed via getters/setters. No `extern` variables.
4. **Buffer flushing**: Ensure KBC is fully read before exit to prevent terminal hangs.
