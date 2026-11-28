# LCOM Duo

A 2D cooperative puzzle-platformer written in **C** for **MINIX 3**, built directly on top of custom low-level hardware device drivers.

Developed for the *Laboratório de Computadores* (LCOM) course at **FEUP** (BSc in Informatics and Computing Engineering, 2026).

---

## Hardware Drivers & Architecture

The game runs without external game engines or high-level graphics frameworks, interfacing directly with PC hardware via MINIX 3 system calls and interrupt handling:

- **i8254 Timer (`lab2`):** Drives the main game loop at a fixed frame rate and handles in-game timing.
- **i8042 Keyboard (`lab3`):** Processes real-time player input via scancode parsing and interrupt subscription.
- **PS/2 Mouse (`lab4`):** Handles cursor movement, packet parsing, and menu/gameplay interaction.
- **VBE Graphics (`lab5`):** Configures video modes, maps VRAM, and renders sprites (XPM) using double buffering to prevent screen tearing.
- **Real-Time Clock (RTC):** Reads system time/date for leaderboard timestamps and time-based HUD elements.

The codebase (`project/src/`) follows an **interrupt-driven architecture** (central event loop dispatching hardware notifications) paired with a state machine separating menus, active gameplay, pause, leaderboard, and end states.

---

## Building & Running

This project targets the **MINIX 3** LCOM virtual machine environment (`lcom_run`).

```bash
# Inside the MINIX 3 VM, navigate to the project directory
cd project

# Compile the project
make

# Run the game
lcom_run proj
```

To clean build artifacts:

```bash
make clean
```

---

## Authors

- **Pedro Vieira** ([@pc-vieira](https://github.com/pc-vieira))
- **Pedro Lopes**
- **Flávio Magalhães**
