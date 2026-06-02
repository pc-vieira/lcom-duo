# LCOM Duo - Project Management & Implementation Plan

This document outlines the workflow and project management strategy for "LCOM Duo," in accordance with the professor's requirements for a structured development process.

## User Review Required

> [!IMPORTANT]
> Please review the GitLab workflow and the initial backlog of issues. Once approved, we can start executing this plan by creating the first branch (`feature/1-project-skeleton`) and working on Issue #1.



---

## 1. Team Workflow & Branching Strategy

To ensure a clean codebase and proper collaboration on GitLab, the team will follow a Feature Branch workflow.

### Branching Naming Convention
- `main`: Production-ready code. Always stable.
- `develop`: Integration branch where all features are merged before final release.
- `feature/<issue-id>-<short-name>`: (e.g., `feature/1-project-skeleton`)
- `fix/<issue-id>-<short-name>`: For bug fixes.

### GitLab Workflow Steps
1. **Assign Issue:** A team member assigns an issue to themselves and moves it to "Doing" on the board.
2. **Create Branch:** Create a branch from `develop` following the naming convention.
3. **Develop & Commit:** Write code, using small, atomic commits with descriptive messages (e.g., `feat(timer): implement timer subscription`).
4. **Merge Request (MR):** Open an MR targeting `develop`. Link the MR to the issue (e.g., "Closes #1").
5. **Code Review:** At least one other team member reviews and approves the MR.
6. **Merge:** Merge the branch into `develop` and delete the feature branch.

---

## 2. GitLab Issue Backlog

The following is the initial issue backlog. Issues in the immediate future (Milestone 1) are highly granular and descriptive. Future milestones are high-level bullet points to be expanded later.

### Milestone 1: Project Skeleton & Device Drivers (Immediate)

#### **Issue #1: Setup Project Directory Skeleton and Makefile**
- **Description:** Establish the foundational directory structure for the project and configure the Makefile to compile our game logic while linking against the static libraries from previous labs.
- **Tasks:**
  - Create `src/game/`, and `src/utils/` directories for game logic.
  - Create `src/main.c` with the `proj_main_loop` entry point.
  - Write a `Makefile` that compiles the project files and configures `LDFLAGS` and `DPADD` to link against the static libraries created in the labs (e.g., `libtimer.a`, `libkbc.a`, `libvideo.a`).
  - Ensure `make` and `lcom_run proj` work without errors.

#### **Issue #2: Integrate Timer and KBC (Keyboard/Mouse) Libraries**
- **Description:** Integrate the hardware driver libraries developed in previous labs (Labs 2, 3, 4) into the project structure without copying their source code.
- **Tasks:**
  - Ensure the labs are compiled into static libraries (`libtimer.a`, `libkbc.a`, etc.).
  - Include the necessary `.h` files from the lab directories in `src/main.c`.
  - Test subscription and unsubscription for IRQ 0 (Timer), IRQ 1 (Keyboard), and IRQ 12 (Mouse) in `proj_main_loop` using the library functions.

#### **Issue #3: Implement Central Event Loop**
- **Description:** Create the core architecture where the game waits for hardware interrupts and dispatches them to respective handlers.
- **Tasks:**
  - Subscribe to Timer, Keyboard, and Mouse.
  - Implement the `driver_receive` loop in `proj_main_loop`.
  - Identify which device triggered the interrupt using the `irq_set` bitmask and call a dummy handler (e.g., printing to standard output).
  - Add an exit condition (e.g., pressing ESC exits the loop cleanly).

#### **Issue #4: Initialize Video Card & Double Buffering**
- **Description:** Link the VBE library from Lab 5, initialize the graphics mode, and set up the double buffer architecture to prevent screen tearing.
- **Tasks:**
  - Link `libvideo.a` from Lab 5 and include its header files.
  - Call the library functions to map VRAM and set mode `0x115`.
  - Allocate a secondary memory buffer (`uint8_t *double_buffer`) of the exact same size as VRAM.
  - Implement primitive drawing functions (or use the library's if they support off-screen drawing) that write exclusively to the double buffer.
  - Create a `swap_buffers` function that copies the double buffer to VRAM on Timer ticks.

---

### Milestone 2: Core Game Logic (Mid-Term)
*(These will be expanded into smaller issues when Milestone 1 is near completion)*

- **Issue #5:** Define Player 1 and Player 2 structs (Position, Velocity, Radius) and render them as basic colored circles.
- **Issue #6:** Implement continuous downward Gravity applied on Timer ticks.
- **Issue #7:** Implement Player 1 Keyboard controls (A/D to move, W to jump).
- **Issue #8:** Implement Player 2 Mouse controls (Left/Right Click to move, Middle Click to jump).
- **Issue #9:** Define Level boundaries/platforms as AABBs (Axis-Aligned Bounding Boxes).
- **Issue #10:** Implement Circle-to-AABB collision detection for platforms and walls.

---

### Milestone 3: Polish & Advanced Features (Long-Term)

- **Issue #11:** Integrate XPM Sprite loading and rendering (replacing basic shapes).
- **Issue #12:** Implement the State Machine (Main Menu, Game Screen, Game Over).
- **Issue #13:** Use Mouse Delta (X/Y) to move a hardware cursor in the Main Menu.
- **Issue #14:** Read exact date/time from the RTC to generate Leaderboard completion timestamps.
- **Issue #15 (Optional):** Implement Serial Port multiplayer/communication if time permits.
