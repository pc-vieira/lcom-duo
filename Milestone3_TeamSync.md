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

## 3. Work Division & Responsibilities (Milestone 3)

### Member A (Rendering & Game State) -> Issues #11 & #12
- **Focus**: Graphical assets integration and UI polish.
- **Tasks**:
  - Load XPM sprites (using `vg_draw_xpm()`) for player characters (replacing simple circles) and wall blocks (replacing lines).
  - Implement a grid/map loader that parses text files (e.g., `level1.txt`) to generate `AABB` platform coordinates dynamically.
- **Branch**: `feature/m3-menu-state`

### Member B (Input & Controls) -> Issue #13
- **Focus**: Hardware cursor feedback and control tuning.
- **Tasks**:
  - Fine-tune mouse cursor responsiveness (scaling, bounds checking, and pointer physics).
  - Assist Member C in linking control structures for the Serial Port multiplayer.
- **Branch**: `feature/m3-controls`

### Member C (Physics, RTC & Serial Port) -> Issues #14 & #15
- **Focus**: Physics collision integration, RTC leaderboard, and optional multiplayer.
- **Tasks**:
  - Finalize and merge `feature/m2-physics` branch to replace the `FLOOR_Y` placeholder with real Circle-to-AABB platform collisions.
  - Integrate the RTC driver (`lab1/rtc.c`) to read current date/time registers.
  - Implement leaderboard file saving and display on high score screens.
  - (Optional) Implement Serial Port UART interrupts for local VM multiplayer.
- **Branch**: `feature/m3-physics-rtc`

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
