# so_long

42 Bangkok Rank 02 project — a 2D top-down tile game written from scratch in strictly 42-Norm C with [MLX42](https://github.com/codam-coding-college/MLX42), zero external `libft`/`get_next_line` dependencies, fixed-layer GPU sprite instancing, and iterative BFS solvability validation.

<p align="center">
  <img src="assets/preview.gif" alt="so_long gameplay preview" />
</p>

## Highlights

- **Strict 42 Mandatory & Bonus split:** `make` builds `./so_long` (mandatory spec, shell move counter); `make bonus` builds `./so_long_bonus` (directional sprite animations, on-screen HUD, `R` level restart) — zero `#ifdef` hacks and zero relinking.
- **Self-contained C codebase:** Minimal in-tree `src/utils/` helpers and a single-pass `read()` map loader (no vendored `libft` or `get_next_line`). `Makefile` auto-clones pinned `MLX42` (`v2.4.1`) on demand and cleans it with `make distclean`.
- **Fixed-layer MLX42 rendering:** Floor, walls, collectibles, exit, and player sprites are placed once with explicit Z-layers. Moving the player or collecting coins updates/toggles existing instances in O(1) — zero sprite stacking.
- **Iterative BFS path validation:** Verifies reachability of every collectible and the exit with a flat heap queue (zero recursion, zero stack-overflow risk).

## Project Structure

```text
.
├── include/
│   ├── config.h          # Tile constants, 121x65 cap, asset paths, error messages
│   ├── types.h           # Core structs (t_map, t_player, t_gfx, t_bfs, t_game)
│   ├── so_long.h         # Shared & mandatory prototypes
│   └── so_long_bonus.h   # Bonus prototypes (HUD, animations, restart)
├── src/
│   ├── core/             # Game lifecycle (init, destroy, error exit)
│   ├── map/              # CLI parsing, single-pass read() loader, validator, BFS
│   ├── gfx/              # MLX42 window/sprite loader & fixed-layer scene manager
│   ├── game/             # Shared movement, coin pickup, exit unlock, win check
│   ├── mandatory/        # Mandatory entrypoint and key hook
│   ├── bonus/            # Bonus entrypoint, key hook, animations, HUD, restart
│   └── utils/            # Self-contained mem/str/io helpers
├── assets/               # 32x32 PNG sprites and valid/invalid .ber maps
└── tests/                # Automated CLI, invalid-map, and Valgrind test suite
```

## Controls

| Key | Mandatory (`./so_long`) | Bonus (`./so_long_bonus`) |
| :--- | :--- | :--- |
| `W` / `↑` | Move up | Move up (animated) |
| `S` / `↓` | Move down | Move down (animated) |
| `A` / `←` | Move left | Move left (animated) |
| `D` / `→` | Move right | Move right (animated) |
| `R` | — | Restart level in place |
| `ESC` | Close window and exit | Close window and exit |

## Map Format (`.ber`)

| Tile | Meaning |
| :---: | :--- |
| `1` | Wall |
| `0` | Empty floor |
| `P` | Player starting position (exactly 1) |
| `C` | Collectible (at least 1) |
| `E` | Exit (exactly 1; walkable while locked, unlocks once all `C` are collected) |

## Prerequisites (Linux)

```bash
sudo apt install cmake libglfw3-dev
```

## Build & Usage

```bash
make                                         # clone MLX42 if needed & build ./so_long
make bonus                                   # build ./so_long_bonus
./so_long assets/maps/valids/map_valid_0.ber
./so_long_bonus assets/maps/valids/map_valid_0.ber
make test                                    # run CLI, invalid-map & Valgrind suite
make clean                                   # remove build/
make fclean                                  # remove binaries, build/, and MLX42/build
make distclean                               # also delete cloned lib/MLX42
```
