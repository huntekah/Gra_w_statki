# Gra_w_statki

Hi!  
This was my collage project.  
I coded this game during 10 days or so.  
~2352 lines of code.  
Feel free to use any part of it if you need, but it would be nice if you let me know you do.  
have fun ;]

---

A 2D Battleship game written in **C++** and **Allegro 5** for a university Object-Oriented Programming course (November 2015), featuring custom low-poly naval artwork, free-form ship construction, hotseat & AI modes, and save/load support.

![Gameplay](docs/gameplay.png)

## Screenshots

| Main Menu | Hotseat Turn Screen |
| :---: | :---: |
| ![Main Menu](docs/menu.png) | ![Turn Transition](docs/turn_transition.png) |

### Ship Placement Phase

![Ship Placement](docs/placement.png)

## How It Plays

- **Free-form ship building** — Rather than fixed classic ships, you build your fleet tile by tile into any contiguous shape (straight, L-shaped, T-shaped, or single-tile boats) within a `10,000`-point budget (`768` pts to start a new ship, `401` pts to extend the current one). Completed ships are automatically buffered so no two ships touch, even diagonally.
- **1 vs 1 (Hotseat)** — Two players share the screen with a darkened transition screen between turns so neither player sees the other's fleet.
- **1 vs AI (with a memory twist)** — The AI favors compact 1–2 tile ships to reduce deductive predictability, then switches between hunting neighbors of damaged tiles and probing open areas. To even the odds, you get a **2-second peek** at the AI's board right after it places its ships.
- **Save & Load** — Click **ZAPISZ** during your turn to save the match state to `plik_zapisu.txt`, and resume anytime via **wczytaj** in the main menu.

### Board Legend

| Tile | Meaning | Tile | Meaning |
| :---: | :--- | :---: | :--- |
| <img src="assets/puste.png" width="32" alt="Water"> | Open water | <img src="assets/nieznane.png" width="32" alt="Unknown"> | Fog of war (unexplored) |
| <img src="assets/statek.png" width="32" alt="Ship"> | Intact ship segment | <img src="assets/zakazane.png" width="32" alt="Blocked / Miss"> | Miss / forbidden buffer zone |
| <img src="assets/zbite.png" width="32" alt="Hit"> | Damaged ship segment | <img src="assets/zatopione.png" width="32" alt="Sunk"> | Sunk ship |

## Building & Running

Originally built with Visual Studio 2015 and Allegro 5.0.10, now updated with a minimal **CMake** setup for modern Allegro 5 on macOS, Linux, and Windows.

### 1. Install Allegro 5

- **macOS (Homebrew):**
  ```bash
  brew install allegro cmake pkg-config
  ```
- **Ubuntu / Debian:**
  ```bash
  sudo apt install liballegro5-dev liballegro-image5-dev liballegro-primitives5-dev liballegro-ttf5-dev liballegro-dialog5-dev cmake pkg-config
  ```
- **Windows (vcpkg):**
  ```powershell
  vcpkg install allegro5
  ```

### 2. Build & Run

```bash
cmake -S . -B build
cmake --build build
./build/gra_w_statki
```

Defaults to `1280x720` (the resolution the game was designed for). You can optionally pass custom dimensions:

```bash
./build/gra_w_statki 1152 648
```

## Project Structure

```text
.
├── CMakeLists.txt   # Cross-platform Allegro 5 build configuration
├── src/             # C++ source and header files (engine, boards, AI, UI, save/load)
├── assets/          # Game sprites, backgrounds, and font
└── docs/            # Screenshots used in this README
```
