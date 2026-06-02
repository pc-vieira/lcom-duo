# LCOM Duo - Design Decisions & Architectural Log

This document records the architectural and design decisions taken during the development of **LCOM Duo**, explaining the rationale, alternatives considered, and why the chosen approaches make the most sense for the MINIX 3 hardware-interfacing environment.

---

## 1. Core Architecture: State Decoupling Pattern

### Context & Goal
LCOM Duo is developed by a team of three in parallel. We need to prevent merge conflicts in code and separate low-level device interrupt drivers from high-level game logic.

### Chosen Approach
We implemented a strict **decoupled state-based architecture**:
1. **Drivers (`main.c` & labs)**: Only capture hardware interrupts and populate a shared `InputState` struct (e.g. `p1_move_left = true`). They do NOT compute player position updates or change game screens directly.
2. **State Manager (`state.c` / `state.h`)**: Manages active menus, screens, coordinates, button hovers, and routes gameplay ticks to the physics engine.
3. **Physics Engine (`physics.c` / `physics.h`)**: Reads `InputState` and applies gravity, velocity updates, and resolves collisions, updating player coordinates.
4. **Render Engine (`video_gr.c` / `state.c` drawing calls)**: Reads player positions and renders them onto the double buffer.

### Alternatives Considered
* **Spaghetti Single Loop**: Handling hardware bytes, physics movement, and drawing calls sequentially inside `proj_main_loop` in `main.c`.
  * *Why rejected:* Working in parallel on separate branches would cause constant merge conflicts in `main.c`. It also violates the separation of concerns, making debugging low-level interrupt issues extremely difficult.

### Benefits of Chosen Approach
* **Parallel Work**: One developer can work on joystick/keyboard input changes without breaking graphics or physics.
* **Testability**: The physics engine can be tested with dummy keyboard values without needing the actual graphics hardware running.

---

## 2. Hazard Data Representation: Enum + Unified Struct

### Context & Goal
We need to model hazards (Lava, Water, Acid) that have different fatal effects on Player 1 (Fire, blue) and Player 2 (Water, red).

### Chosen Approach
We use a **Hazard Type Enum** (`HazardType`) combined with a **Unified AABB Struct** (`Hazard`):
```c
typedef enum {
    HAZARD_LAVA,
    HAZARD_WATER,
    HAZARD_ACID
} HazardType;

typedef struct {
    AABB bounds;       // Position and size (AABB)
    HazardType type;   // Lava, Water, or Acid
} Hazard;
```

### Alternatives Considered
1. **Separate Arrays/Structs for each Hazard Type**: e.g., `LavaPool lava_pools[5]`, `WaterPool water_pools[5]`.
   * *Why rejected:* Every time we want to check collisions or draw, we would have to loop through 3 different arrays separately. This duplicates collision code and loop logic.
2. **Polymorphic/Function Pointer Approach**: Using a `void *` data field and callback function pointers for hazard effects.
   * *Why rejected:* Overkill and overly complex for a standard C project on bare-metal MINIX. It also increases memory overhead and makes serialization/file-saving harder.

### Benefits of Chosen Approach
* **Single Loop Collisions**: We can store all hazards in a single flat array `Hazard hazards[]` and run a single loop to check player overlaps.
* **Extensibility**: If we decide to add a new hazard (e.g. Spike trap), we simply add `HAZARD_SPIKES` to the enum and add its behavior to the switch statement, without modifying struct types or duplicating arrays.

---

## 3. Collision Resolution: Independent Axis Projection (X & Y split)

### Context & Goal
When a player character (Circle) collides with a platform (AABB), they must stop moving into the platform but continue sliding along the walls or floor naturally.

### Chosen Approach
We resolve collisions on the **X-axis and Y-axis independently**:
1. Apply velocity X to character position.
2. Check collisions; if a collision occurs, clamp the player's X position to the edge of the block and set velocity X to 0.
3. Apply velocity Y (including gravity) to character position.
4. Check collisions; if a collision occurs, clamp the player's Y position to the floor/ceiling edge, set velocity Y to 0, and update "grounded" state.

### Alternatives Considered
* **Diagonal Vector Correction (Minimum Translation Vector - MTV)**: Calculating the 2D collision vector and pushing the player out along the shortest path.
  * *Why rejected:* Corner cases often cause players to "pop" through floors or walls when falling at high speeds, and coding floating-point vector projections in bare-metal C is prone to rounding errors and lag.

### Benefits of Chosen Approach
* **Natural Sliding**: Splitting X and Y naturally allows players to slide along walls while falling or jumping, which is crucial for smooth platformer gameplay.
* **Robustness**: Prevents clipping through floors/ceilings since vertical gravity resolution is separated from horizontal movement.

---

## 4. Library Linking Order in Makefiles

### Context & Goal
The project relies on compiling driver modules (`libtimer.a`, etc.) from previous labs and linking them alongside the LCF framework.

### Chosen Approach
We place `-llcf` at the very end of the `LDADD` variable:
```makefile
LDADD += -lvideo -lmouse -lkbd -ltimer -llcf
```

### Alternatives Considered
* **Placing `-llcf` at the beginning of `LDADD`**:
  * *Why rejected:* The LCF framework contains empty stubs for lab functions. If `-llcf` is linked first, the linker will bind to the empty stubs rather than our custom-developed functions in `libkbd.a` or `libtimer.a`, causing the game to crash or execute empty code.

### Benefits of Chosen Approach
* **Correct Binding**: Placing it last ensures the compiler uses our custom interrupt handlers and helper functions first, only falling back to LCF where required.

---

## 5. Key Data Representation: Circle/Position + Radius

### Context & Goal
We need to model collectible keys on the map that players can pick up. We want a fast, simple method to check if a player overlaps with a key.

### Chosen Approach
We represent keys with a center point `(x, y)` and a `radius` (effectively treating them as circles):
```c
typedef struct {
    int x;
    int y;
    int radius;
    uint32_t color;
    bool collected;
} Key;
```

### Alternatives Considered
* **AABB Bounds**: Treating keys as small rectangles and using AABB-to-Circle overlap checks.
  * *Why rejected:* The circle-to-AABB overlap calculation is more complex than simple circle-to-circle distance checks.
* **Point-to-Circle**: Treating the key as a single point `(x, y)` and checking if the player's circle contains it.
  * *Why rejected:* This requires players to touch the exact center of the key, which makes collision feel unresponsive or too strict.

### Benefits of Chosen Approach
* **Simplest Math**: Collision checking is a single line: `dx*dx + dy*dy < (player.radius + key.radius)*(player.radius + key.radius)`. This is highly optimized for performance and very easy to read.

---

## 6. Playable Level Design & Spawn Strategy

### Context & Goal
We need to design a test level that incorporates all hazards (Lava, Water, Acid), keys, doors, and pressure plates, while remaining fun, readable, and beatable.

### Chosen Approach
We spawn both players on the **far left** (`x = 40` and `x = 100`) and establish a cooperative flow:
1. **Left Zone**: Safe ground. A pressure plate (Plate 0) opens Door 0.
2. **First Hazard (Lava, x=180)**: Blue player (immunes Water) must jump over it. Red player (immunes Lava) can walk through it to stand on Plate 0, holding Door 0 open for Blue.
3. **Middle Zone**: Acid pool under the floating platform. Both players must jump over the Acid and jump onto the floating platform to collect keys.
4. **Second Hazard (Water, x=520)**: Blue player can walk through. Red player must jump over.
5. **Exit Zone**: A second door (Door 1) blocks the exit, opened only when a player stands on Plate 1 on top of the platform.

### Alternatives Considered
* **Asymmetric Spawning**: Spawning P1 at the far left and P2 at the far right.
  * *Why rejected:* If P2 starts at the right, they are separated from the buttons/doors and can be immediately trapped or killed by adjacent pools without any way to communicate or coordinate first. Spawning together allows they to cross hazards sequentially.

### Benefits of Chosen Approach
* **Cooperation**: Forces players to collaborate (one player holds a door open while the other crosses, and then they swap roles).
* **Progression**: The layout acts as a natural tutorial, introducing Lava first, then Acid/Plates, then Water, and finally the Exit.

---

## 7. Dead Player Interaction Restrictions

### Context & Goal
If a player dies, they should no longer affect level elements. For example, if they die while standing on a pressure plate (lever), they should release it.

### Chosen Approach
We explicitly check the player's alive status (`!p->dead`) before evaluating pressure plate activation or key pickups.

### Alternatives Considered
* **Implicit Physics Halt**: Freezing the player's position but still running collisions.
  * *Why rejected:* If the player dies directly on top of a plate (e.g. falling into acid near a button), they would keep the plate pressed indefinitely. This violates game logic (a dead player cannot weigh down a plate or collect keys).

### Benefits of Chosen Approach
* **Realism & Logic**: Matches expected platformer mechanics (death disables all interactions).
* **Solves softlocks**: Prevents players from solving puzzles post-mortem.

---

## 8. Sprite Asset Caching vs On-the-Fly XPM Parsing

### Context & Goal
The game uses multiple 16x16 XPM3 sprites to visually represent players, tiles (stone, lava, water, acid), doors, and cursors. These elements are drawn repeatedly on every frame. We need a way to render them without impacting the frame rate (60 FPS) on the MINIX 3 platform.

### Chosen Approach
We implement **Sprite Caching (Pre-loading)**:
1. Define a unified `Sprite` structure that holds a pre-loaded, parsed array of 32-bit direct color pixels (`uint32_t *map`) alongside its dimensions (`width`, `height`).
2. Load all sprite assets using `xpm_load()` exactly **once** during `init_game_state()`.
3. In `draw_current_state()`, we draw sprites directly by looping over the cached pixel map and copying values directly to the double buffer, skipping transparency chroma-key colors.
4. Call `cleanup_game_state()` to free all allocated sprite memory at program shutdown.

### Alternatives Considered
* **On-the-Fly XPM Loading inside Drawing Calls**:
  * *Why rejected:* Calling `xpm_load()` and `free()` inside the drawing loop on every frame is extremely slow. `xpm_load` parses XPM text strings, matches color chars, and calls `malloc()` under the hood. Tiling platforms and drawing players dynamically this way results in thousands of allocations and parsing loops per second, causing severe frame drops (lag) and missed hardware interrupts/input stutters.

### Benefits of Chosen Approach
* **60 FPS Performance**: Drawing becomes a simple, fast memory copy operation.
* **Leak-Free Memory Safety**: Centralizing allocation in `init_game_state()` and deallocation in `cleanup_game_state()` ensures clean resource tracking.



