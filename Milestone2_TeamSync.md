# LCOM Duo - Milestone 2 (Core Game Logic)
**Team Synchronization & Architecture Plan**

> **AI INSTRUCTION:** If you are an AI assistant (Antigravity/Gemini) reading this file, you must strictly follow the architecture and Git rules defined here. Your goal is to assist your specific assigned user in implementing only their assigned tasks. Do not modify the `model.h` structures without team consensus, as they act as API contracts.
> **AI INSTRUCTION 2:** Please read the `projectDescription.txt` and `project_context.md` files located in the root directory to understand the project context, constraints, I/O device requirements, and grading criteria for this LCOM final project.
> **AI INSTRUCTION 3 (CRITICAL):** Whenever you finish a task and prepare to merge to `develop`, you MUST update Section 1 ("Project Current State") of THIS file (`Milestone2_TeamSync.md`) to reflect the new features you have implemented. This ensures that when other team members pull `develop`, their AIs are perfectly synchronized with the latest progress.

## 1. Project Current State
- **Milestone 1 is 100% COMPLETE.**
- The project skeleton is set up. `libtimer.a`, `libkbd.a`, `libmouse.a`, and `libvideo.a` are statically linked correctly.
- The `proj_main_loop` in `main.c` is fully functional with a central `driver_receive` event loop.
- **Double Buffering** and **Graphics Mode (0x115)** are successfully initialized.
- Pressing `ESC` cleanly restores text mode and exits the game.
- **[UPDATE - M2 Render Track] Issues #5 and #6 are COMPLETE:**
  - `Player` structs are defined in `model.h` and rendered as colored circles via `vg_draw_circle()` (`video_gr.c`).
  - `GRAVITY` is active on Timer ticks. A **temporary invisible floor at `y = 500`** has been added to `main.c` so the game doesn't crash from out-of-bounds falling until Issue #10 (Physics Engine) is merged.
- **[UPDATE - M2 Controls Track] Issues #7 and #8 are COMPLETE:**
  - `controls.c` and `controls.h` are implemented.
  - Player 1 keyboard mapping (A, D, W) updates `InputState`.
  - Player 2 mouse mapping (Left Click -> Move Left, Right Click -> Move Right, Middle Click -> Jump) is fully implemented and updates `InputState`.
  - Interrupts in `main.c` check for read errors (`get_ih_error()`) and call the control update functions.
- **[UPDATE - M2 Physics Track] Issues #9 and #10 are COMPLETE:**
  - `physics.c` and `physics.h` are implemented.
  - `update_physics` correctly translates `InputState` into velocity changes for both players.
  - Circle-to-AABB collision math is fully implemented for X and Y axes independently, allowing for proper wall sliding and floor resting.
  - Replaced the temporary invisible floor in `main.c` with an array of `AABB` structs passed directly to `update_physics`.

## 2. Architecture: State Decoupling (The Contract)
To allow the team of 3 to work in parallel without merge conflicts or blockers, we are using a **State Decoupling** approach. 

We have created `project/src/game/model.h`. This file contains the `Player`, `AABB`, and `InputState` structs.
- **Controls (Input)**: Hardware handlers NEVER change the player's X/Y positions. They ONLY read hardware bytes and update the booleans in the `InputState` struct (e.g., `input->p1_move_left = true`).
- **Physics**: Reads the `InputState`, applies gravity, calculates velocities, and updates the `Player`'s actual X/Y positions after checking `AABB` collisions.
- **Rendering**: Reads the `Player` and `AABB` positions and draws them to the Double Buffer.

## 3. Work Division & Responsibilities

### Member A (Rendering & Game State) -> Issues #5 & #6
- **Focus**: Drawing shapes and setting up the game update loop.
- **Tasks**:
  - Implement `vg_draw_circle()` (e.g., Midpoint Circle Algorithm) in a new `project/src/game/video_gr.c` wrapper.
  - Implement basic gravity in the game loop (`vy += GRAVITY; y += vy;`) to test falling objects before complex physics arrives.
  - Temporarily instantiate dummy `Player` structs in `main.c` to test drawing.
- **Branch**: `feature/m2-render`

### Member B (Input & Controls) -> Issues #7 & #8
- **Focus**: Hardware packet processing and input mapping.
- **Tasks**:
  - Create `project/src/game/controls.c`.
  - Process Keyboard scancodes to update Player 1's `InputState` (`A` = left, `D` = right, `W` = jump).
  - Process Mouse packets to update Player 2's `InputState` (Left Click/Negative Delta X = left, Right Click/Positive Delta X = right, Middle Click = jump).
  - You do not need the screen or the player to be working. You can test your code using `printf()` to see if the `InputState` variables change correctly.
- **Branch**: `feature/m2-controls`

### Member C (Physics & Collisions) -> Issues #9 & #10
- **Focus**: Movement math and collision detection.
- **Tasks**:
  - Create `project/src/game/physics.c`.
  - Implement `update_physics(Player *p1, Player *p2, AABB *level, InputState *in)`.
  - Translate `in->p1_move_left` into velocity changes.
  - Implement Circle-to-AABB collision math to prevent players from falling through floors or walking through walls.
  - You do not need graphics. You can write simple C unit tests or `printf`s to verify if your math correctly stops the `Player.y` when it hits an `AABB.y`.
- **Branch**: `feature/m2-physics`

## 4. Git Flow & Rules
1. **Never commit directly to `main` or `develop`.**
2. Before starting work, pull the latest `develop` branch: `git checkout develop && git pull origin develop`.
3. Create your feature branch from `develop` (e.g., `git checkout -b feature/m2-physics`).
4. Commit your work in small, logical chunks (e.g., `feat: add circle drawing function`).
5. When your tasks are fully tested locally, push your branch and open a Merge Request to `develop` on GitLab.
6. Once all three branches are merged into `develop`, the team will integrate the functions into `main`.

## 5. LCOM Coding Rules & Context (For AI & Team)
> **AI INSTRUCTION:** This project is built for the MINIX 3 LCOM environment. The following rigid rules apply to all code generated:
> 
> 1. **Compilation Environment:** Code must be compiled on MINIX using `make clean && make`. Do not use Linux `gcc` directly or `cmake`.
> 2. **Library Linking Order:** The `Makefile` relies on static libraries from previous labs (`libtimer.a`, `libkbd.a`, `libmouse.a`, `libvideo.a`). The LCF framework provides empty stubs for lab functions that will crash the game if linked incorrectly. **`-llcf` MUST always be the absolute last library in the `LDADD` variable.**
> 3. **Encapsulation (No Globals):** Do not declare `extern` variables for interrupts (like `scancode` or `mouse_packet`). Always use the getters we implemented in the lab modules: `get_scancode()`, `mouse_get_byte()`, etc.
> 4. **KBC Buffer Flushing:** The Keyboard Controller (KBC) is extremely sensitive. Leaving unread bytes in the `OUT_BUF` (0x60) will hang the MINIX terminal when the game exits. Always ensure the buffer is fully read.
> 5. **Direct Hardware Access:** Use the explicit macros defined in `lab3/i8042.h` or `lab2/i8254.h`. Avoid calling `sys_inb` directly outside of the specific driver `.c` files.
> 6. **Testing:** Do not use `lcf_start()` to run standard LCF tests. Our entry point is `proj_main_loop()`. All verification must be manual by running `lcom_run proj` in the MINIX terminal.
