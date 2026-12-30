*This project has been created as part of the 42 curriculum by sklaokli.*

# Starbound Knight (`so_long`)

<p align="center">
  <img src="docs/preview.gif" alt="Starbound Knight (so_long) gameplay preview" />
</p>

## Description

**Starbound Knight** (`so_long`) is a 2D top-down tile game written from scratch in strictly 42-Norm C using [MLX42](https://github.com/codam-coding-college/MLX42). The player navigates a walled dungeon to collect every collectible (`C`) and reach the exit (`E`) in as few moves as possible.

### Key Technical Choices
- **Strict 42 Mandatory & Bonus separation:**
  - `make` builds **`./so_long`** (mandatory spec only: requires `<map.ber>`, strictly accepts `0 1 C E P`, prints every move to `stdout`, closes cleanly on win / `ESC` / `×`).
  - `make bonus` builds **`./so_long_bonus`** (all bonus code in `src_bonus/` and `include/so_long_bonus.h`: patrolling `'X'` enemies with lose condition, 3-frame directional knight / 4-frame coin / 4-frame enemy animations, 60 FPS smooth tile gliding, live on-screen HUD, `R` restart, and an interactive 9-level Campaign Menu with seamless `[Enter]` next-level transitions).
- **Self-contained C codebase:** Minimal in-tree helpers in `src/utils/` and a single-pass `read()` map loader (no vendored `libft` or `get_next_line`). Compiled with `-fno-builtin` so only subject-allowed external functions appear in the binary. `Makefile` auto-clones pinned `MLX42` (`v2.4.1`) on demand and cleans it via `make distclean`.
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
│   ├── so_long.h         # Mandatory prototypes
│   └── so_long_bonus.h   # Bonus-only prototypes
├── maps/                 # Playable .ber levels (01_minimal..14_massive)
├── src/
│   ├── main.c            # Mandatory entrypoint
│   ├── map/              # args.c, loader.c, validate.c, bfs.c
│   ├── gfx/              # window.c, scene.c
│   ├── game/             # lifecycle.c, input.c, move.c
│   └── utils/            # io.c, mem.c, str.c
├── src_bonus/
│   ├── main.c            # Bonus entrypoint (Campaign Menu / direct map)
│   ├── map/              # args.c, loader.c, validate.c, bfs.c
│   ├── gfx/              # window.c, scene.c, backdrop.c, sprites.c, coin.c, hud.c
│   ├── game/             # lifecycle.c, input.c, move.c, loop.c, restart.c
│   ├── enemy/            # enemy_init.c, enemy.c
│   ├── menu/             # levels.c, menu.c
│   └── utils/            # io.c, mem.c, str.c
├── textures/
│   ├── tiles/            # floor.png, wall.png, exit_closed.png, exit_open.png
│   ├── collectible/      # frame_{0..3}.png (4-frame floating & sparkling star)
│   ├── player/           # idle_*, walk0_*, walk1_* for up/down/left/right
│   └── enemy/            # frame_{0..3}.png (4-frame bouncing patrol sprite)
└── tests/
    ├── invalid/          # Error-handling & BFS regression fixtures
    ├── run_tests.sh      # Automated CLI, invalid-map, and Valgrind test suite
    └── valgrind.supp     # Valgrind suppressions for Linux GLFW/GTK/Mesa drivers
```

### Map Format (`.ber`)

| Tile | Scope | Meaning |
| :---: | :---: | :--- |
| `1` | Mandatory & Bonus | Wall (must enclose all borders) |
| `0` | Mandatory & Bonus | Empty walkable floor |
| `P` | Mandatory & Bonus | Player start (exactly `1`) |
| `C` | Mandatory & Bonus | Collectible (at least `1`) |
| `E` | Mandatory & Bonus | Exit (exactly `1`; unlocks once all `C` are collected) |
| `X` | Bonus only | Patrolling enemy (touching one ends the game) |

## Instructions

### Prerequisites (Linux)

Requires `cc`, `make`, `cmake`, and GLFW/OpenGL development headers:

```bash
sudo apt update && sudo apt install cmake libglfw3-dev
```

### Build

```bash
make            # auto-clone MLX42 (v2.4.1) if missing & build ./so_long
make bonus      # build ./so_long_bonus
make test       # run CLI, invalid-map, mandatory/bonus & Valgrind suite
make leak       # run live Valgrind check (optionally MAP=maps/08_intro_hall.ber)
make clean      # remove build/
make fclean     # remove binaries, build/, and lib/MLX42/build
make distclean  # also remove cloned lib/MLX42
```

### Execution

```bash
# Mandatory
./so_long maps/03_basic.ber

# Bonus (interactive 9-level Campaign Menu or direct map launch)
./so_long_bonus
./so_long_bonus maps/08_intro_hall.ber
```

### Controls

| Key | Mandatory (`./so_long`) | Bonus (`./so_long_bonus`) |
| :--- | :--- | :--- |
| `W`/`S`/`A`/`D` or Arrows | Move player (prints moves to shell) | Smooth glide (in-game) / navigate (menu) |
| `Enter` / `Space` | — | Start level (menu) / next level (on clear) |
| `R` | — | Restart / retry current level in place |
| `M` | — | Return to Level Select Menu |
| `ESC` / Window `×` | Close window and exit cleanly | Close window and exit cleanly |

## Resources

- [Codam MLX42 Documentation](https://github.com/codam-coding-college/MLX42) — graphics window, PNG textures, GPU sprite instancing, hooks, and `mlx_put_string`.
- [42 Norm (v4)](https://github.com/42School/norminette) — C coding standard enforced across all mandatory and bonus files.
- [Breadth-First Search (BFS)](https://en.wikipedia.org/wiki/Breadth-first_search) — graph traversal used for iterative map solvability validation.
- [itch.io 2D Assets](https://itch.io/game-assets) — inspiration and reference for 2D top-down pixel-art tilesets and sprites.

### AI Usage
AI tools were used as a development assistant during the v2 from-scratch rewrite to design the decoupled module architecture, implement the iterative BFS validator, fixed-layer MLX42 sprite engine, smooth interpolation, patrolling enemies, coin animations, campaign menu, automated Valgrind test script, and pixel-art sprite frames, as well as to audit the project against Subject v5.0 and 42 Norm rules. All code was reviewed, compiled with `-Wall -Wextra -Werror`, checked for memory leaks with Valgrind, and tested interactively.
