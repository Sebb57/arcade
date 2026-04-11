# ARCADE

## Project summary

Arcade is a modular retro gaming platform written in C++ that acts as a core launcher capable of loading both games and graphical libraries at runtime through shared libraries (`.so`), allowing the user to switch dynamically between multiple game modules and rendering backends without recompiling the program.

## Project structure

```text
.
├── arcade
├── CMakeLists.txt
├── lib/
│   ├── arcade_ncurses.so
│   ├── arcade_sdl2.so
│   ├── arcade_sfml.so
│   ├── arcade_snake.so
│   ├── arcade_qix.so
│   ├── arcade_minesweeper.so
│   └── ...
├── src/
├── include/
├── bonus/
└── doc/
```

## Getting Started

### Prerequisites

- Linux or UNIX system
- `cmake`, `g++`, `ncurses`, `sfml`, `sdl2`, `allegro5` installed

### Installation

1. **Clone the repository**:
   ```bash
   git clone https://github.com/EpitechPGE2-2025/G-OOP-400-BDX-4-1-arcade-7.git arcade
   cd arcade
   ```

2. **Build**

```bash
cmake -S . -B build
cmake --build .
```

3. **Have fun**
```bash
./arcade ./lib/arcade_<graphical_library>.so 
```

## Controls

- **Arrow keys**: navigate through the menu
- **Enter**: launch the selected game or graphical library
- **Escape**: exit the arcade directly
- **Q**: quit the current game (or exit the arcade if in the menu)
- **A**: switch directly to the next game
- **Z**: switch directly to the next graphical library
