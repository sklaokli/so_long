*This project has been created as part of the 42 curriculum by sklaokli.*

# so_long

<p align="center">
  <img src="docs/preview.gif" alt="so_long gameplay preview" />
</p>

## Description

**so_long** is a 2D top-down tile game written from scratch in strictly 42-Norm C using [MLX42](https://github.com/codam-coding-college/MLX42). The player navigates a walled dungeon to collect every collectible (`C`) and reach the exit (`E`) in as few moves as possible.

### Key Technical Choices
- **Strict Mandatory & Bonus separation:** `make` produces `./so_long` (mandatory spec with shell move counter and strict `0 1 C E P` map alphabet); `make bonus` produces `./so_long_bonus` (sprite animations, on-screen HUD, patrolling enemies `X` with lose condition, and `R` in-place restart) with zero `#ifdef` hacks and zero relinking.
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
│   ├── so_long.h         # Shared & mandatory prototypes
│   └── so_long_bonus.h   # Bonus prototypes (HUD, animations, enemies, restart)
├── maps/
│   ├── valid/            # Standard valid .ber levels
│   ├── invalid/          # Error-handling & BFS regression maps
│   └── bonus/            # Bonus .ber levels with patrolling enemies ('X')
├── src/
│   ├── main.c            # Mandatory entrypoint
│   ├── game/             # lifecycle.c, move.c, input.c
│   ├── gfx/              # window.c, scene.c
│   ├── map/              # args.c, loader.c, validate.c, bfs.c
│   ├── utils/            # io.c, mem.c, str.c
│   └── bonus/            # main_bonus.c, input_bonus.c, anim_bonus.c, hud_bonus.c,
│                         # enemy_init_bonus.c, enemy_bonus.c, restart_bonus.c
├── textures/
│   ├── tiles/            # floor.png, wall.png, collectible.png, exit_closed.png, exit_open.png
│   ├── player/           # idle_{up,down,left,right}.png, move_{up,down,left,right}.png
│   └── enemy/            # frame_0.png, frame_1.png
└── tests/
    └── run_tests.sh      # Automated CLI, invalid-map, and Valgrind test suite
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
make clean      # remove build/
make fclean     # remove binaries, build/, and lib/MLX42/build
make distclean  # also remove cloned lib/MLX42
```

### Execution

```bash
# Mandatory
./so_long maps/valid/03_basic.ber

# Bonus (with patrolling enemies, sprite animations, HUD, and R restart)
./so_long_bonus maps/bonus/01_intro_hall.ber
./so_long_bonus maps/bonus/06_citadel_vault.ber
```

### Controls

| Key | Mandatory (`./so_long`) | Bonus (`./so_long_bonus`) |
| :--- | :--- | :--- |
| `W` / `↑` | Move up | Move up (animated, fixed hold speed) |
| `S` / `↓` | Move down | Move down (animated, fixed hold speed) |
| `A` / `←` | Move left | Move left (animated, fixed hold speed) |
| `D` / `→` | Move right | Move right (animated, fixed hold speed) |
| `R` | — | Restart level in place |
| `ESC` / Window `×` | Close window and exit cleanly | Close window and exit cleanly |

## Resources

- [Codam MLX42 Documentation](https://github.com/codam-coding-college/MLX42) — graphics window, PNG textures, GPU sprite instancing, hooks, and `mlx_put_string`.
- [42 Norm (v4)](https://github.com/42School/norminette) — C coding standard enforced across all mandatory and bonus files.
- [Breadth-First Search (BFS)](https://en.wikipedia.org/wiki/Breadth-first_search) — graph traversal used for iterative map solvability validation.
- [itch.io 2D Assets](https://itch.io/game-assets) — inspiration and reference for 2D top-down pixel-art tilesets and sprites.

### AI Usage
AI tools were used as a development assistant during the v2 from-scratch rewrite to design the decoupled module architecture, implement the iterative BFS validator, fixed-layer MLX42 sprite engine, patrolling enemy bonus, automated Valgrind test script, and pixel-art enemy sprite frames, as well as to audit the project against Subject v5.0 and 42 Norm rules. All code was reviewed, compiled with `-Wall -Wextra -Werror`, checked for memory leaks with Valgrind, and tested interactively.
