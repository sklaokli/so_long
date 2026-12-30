*This project has been created as part of the 42 curriculum by sklaokli.*

# so_long

<p align="center">
  <img src="docs/preview.gif" alt="so_long gameplay preview" />
</p>

## Description

**so_long** is a 2D top-down tile game written from scratch in strictly 42-Norm C using [MLX42](https://github.com/codam-coding-college/MLX42). The player navigates a walled dungeon to collect every collectible (`C`), dodge patrolling enemies (`X`), and reach the exit (`E`) in as few moves as possible.

### Key Technical Choices
- **Unified `./so_long` executable with Campaign Menu:** Launching `./so_long` with no arguments opens an in-window **Level Select Menu** (9 curated levels, session `[x]` completion tracking, seamless `[Enter]` next-level transitions without closing the window, and dedicated 32px HUD bar). Launching `./so_long <map.ber>` still jumps directly into any custom `.ber` level.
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
│   ├── levels/           # Playable .ber levels (01_minimal..14_massive)
│   └── invalid/          # Error-handling & BFS regression fixtures
├── src/
│   ├── main.c            # Entrypoint (campaign menu or custom map launch)
│   ├── map/              # args.c, loader.c, validate.c, bfs.c
│   ├── gfx/              # backdrop.c, window.c, scene.c, coin.c, hud.c
│   ├── game/             # lifecycle.c, input.c, move.c, loop.c, restart.c
│   ├── menu/             # levels.c, menu.c
│   ├── enemy/            # init.c, patrol.c
│   └── utils/            # io.c, mem.c, str.c
├── textures/
│   ├── tiles/            # floor.png, wall.png, exit_closed.png, exit_open.png
│   ├── collectible/      # frame_{0..3}.png (4-frame floating & sparkling star)
│   ├── player/           # idle_*, walk0_*, walk1_* for up/down/left/right
│   └── enemy/            # frame_{0..3}.png (4-frame bouncing patrol sprite)
└── tests/
    ├── run_tests.sh      # Automated CLI, invalid-map, and Valgrind test suite
    └── valgrind.supp     # Valgrind suppressions for Linux GLFW/GTK/Mesa drivers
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
make leak       # run live Valgrind check (optionally MAP=maps/levels/08_intro_hall.ber)
make clean      # remove build/
make fclean     # remove ./so_long, build/, and lib/MLX42/build
make distclean  # also remove cloned lib/MLX42
```

### Execution

```bash
./so_long                                  # open interactive 9-level Campaign Menu
./so_long maps/levels/03_basic.ber         # launch any level directly
./so_long maps/levels/13_citadel_vault.ber
```

### Controls

| Key | Action |
| :--- | :--- |
| `W`/`S`/`A`/`D` or Arrows | Move player (in-game) / navigate levels (in menu) |
| `Enter` / `Space` | Start selected level (menu) / advance to next level (on clear) |
| `R` | Restart / retry current level in place |
| `M` | Return to Level Select Menu |
| `ESC` / Window `×` | Close window and exit cleanly |

## Resources

- [Codam MLX42 Documentation](https://github.com/codam-coding-college/MLX42) — graphics window, PNG textures, GPU sprite instancing, hooks, and `mlx_put_string`.
- [42 Norm (v4)](https://github.com/42School/norminette) — C coding standard enforced across all source and header files.
- [Breadth-First Search (BFS)](https://en.wikipedia.org/wiki/Breadth-first_search) — graph traversal used for iterative map solvability validation.
- [itch.io 2D Assets](https://itch.io/game-assets) — inspiration and reference for 2D top-down pixel-art tilesets and sprites.

### AI Usage
AI tools were used as a development assistant during the v2 from-scratch rewrite to design the decoupled module architecture, implement the iterative BFS validator, fixed-layer MLX42 sprite engine, smooth interpolation, patrolling enemies, coin animations, automated Valgrind test script, and pixel-art sprite frames, as well as to audit the project against Subject v5.0 and 42 Norm rules. All code was reviewed, compiled with `-Wall -Wextra -Werror`, checked for memory leaks with Valgrind, and tested interactively.
