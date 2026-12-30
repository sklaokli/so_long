*This project has been created as part of the 42 curriculum by sklaokli.*

# so_long

<p align="center">
  <img src="docs/preview.gif" alt="so_long gameplay preview" />
</p>

## Description

**so_long** is a 2D top-down tile game written from scratch in strictly 42-Norm C using [MLX42](https://github.com/codam-coding-college/MLX42). The player navigates a walled dungeon to collect every collectible (`C`), dodge patrolling enemies (`X`), and reach the exit (`E`) in as few moves as possible.

### Key Technical Choices
- **Unified `./so_long` executable:** `make` builds a single `./so_long` binary featuring smooth 60 FPS tile gliding, 3-frame directional knight animations, 4-frame floating/sparkling collectibles, 4-frame patrolling enemies with lose condition, live on-screen HUD, and `R` in-place restart.
- **Self-contained C codebase:** Minimal in-tree helpers in `src/utils/` and a single-pass `read()` map loader (no vendored `libft` or `get_next_line`). `Makefile` auto-clones pinned `MLX42` (`v2.4.1`) on demand and cleans it via `make distclean`.
- **Fixed-layer GPU instancing:** Floor, walls, collectibles, exit, enemies, and player sprites are placed once at startup across explicit Z-layers. Moving actors or collecting items updates/toggles existing instances in O(1) without stacking new images.
- **Iterative BFS path validation:** Verifies reachability of every collectible and the exit using a flat heap queue (zero recursion, zero stack-overflow risk).

### Project Structure

```text
.
├── Makefile
├── README.md
├── docs/
│   └── preview.gif
├── include/
│   ├── config.h          # Tile chars, 121x65 cap, timings, texture paths, errors
│   ├── types.h           # Core structs (t_map, t_enemy, t_player, t_gfx, t_bfs, t_game)
│   └── so_long.h         # Module prototypes
├── maps/
│   ├── valid/            # Standard .ber levels (01_minimal..08_massive)
│   ├── bonus/            # Enemy-patrol .ber levels (01_intro_hall..06_citadel_vault)
│   └── invalid/          # Error-handling & BFS regression fixtures
├── src/
│   ├── main.c            # Entrypoint and game startup
│   ├── map/              # args.c, loader.c, validate.c, bfs.c
│   ├── gfx/              # window.c, scene.c, coin.c, hud.c
│   ├── game/             # lifecycle.c, input.c, move.c, loop.c, restart.c
│   ├── enemy/            # init.c, patrol.c
│   └── utils/            # io.c, mem.c, str.c
├── textures/
│   ├── tiles/            # floor.png, wall.png, exit_closed.png, exit_open.png
│   ├── collectible/      # frame_{0..3}.png (4-frame floating & sparkling star)
│   ├── player/           # idle_*, walk0_*, walk1_* for up/down/left/right
│   └── enemy/            # frame_{0..3}.png (4-frame bouncing patrol sprite)
└── tests/
    └── run_tests.sh      # Automated CLI, invalid-map, and Valgrind test suite
```

### Map Format (`.ber`)

| Tile | Meaning |
| :---: | :--- |
| `1` | Wall (must enclose all borders) |
| `0` | Empty walkable floor |
| `P` | Player start (exactly `1`) |
| `C` | Collectible (at least `1`) |
| `E` | Exit (exactly `1`; unlocks once all `C` are collected) |
| `X` | Patrolling enemy (optional; touching one ends the game) |

## Instructions

### Prerequisites (Linux)

Requires `cc`, `make`, `cmake`, and GLFW/OpenGL development headers:

```bash
sudo apt update && sudo apt install cmake libglfw3-dev
```

### Build

```bash
make            # auto-clone MLX42 (v2.4.1) if missing & build ./so_long
make test       # run CLI, invalid-map & Valgrind test suite
make clean      # remove build/
make fclean     # remove ./so_long, build/, and lib/MLX42/build
make distclean  # also remove cloned lib/MLX42
```

### Execution

```bash
./so_long maps/valid/03_basic.ber
./so_long maps/bonus/01_intro_hall.ber
./so_long maps/bonus/06_citadel_vault.ber
```

### Controls

| Key | Action |
| :--- | :--- |
| `W` / `↑` | Move up (tap or hold for smooth glide) |
| `S` / `↓` | Move down |
| `A` / `←` | Move left |
| `D` / `→` | Move right |
| `R` | Restart level in place |
| `ESC` / Window `×` | Close window and exit cleanly |

## Resources

- [Codam MLX42 Documentation](https://github.com/codam-coding-college/MLX42) — graphics window, PNG textures, GPU sprite instancing, hooks, and `mlx_put_string`.
- [42 Norm (v4)](https://github.com/42School/norminette) — C coding standard enforced across all source and header files.
- [Breadth-First Search (BFS)](https://en.wikipedia.org/wiki/Breadth-first_search) — graph traversal used for iterative map solvability validation.
- [itch.io 2D Assets](https://itch.io/game-assets) — inspiration and reference for 2D top-down pixel-art tilesets and sprites.

### AI Usage
AI tools were used as a development assistant during the v2 from-scratch rewrite to design the decoupled module architecture, implement the iterative BFS validator, fixed-layer MLX42 sprite engine, smooth interpolation, patrolling enemies, coin animations, automated Valgrind test script, and pixel-art sprite frames, as well as to audit the project against Subject v5.0 and 42 Norm rules. All code was reviewed, compiled with `-Wall -Wextra -Werror`, checked for memory leaks with Valgrind, and tested interactively.
