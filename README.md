# so_long

42 Bangkok Rank 02 project — a 2D top-down tile game built in C with [MLX42](https://github.com/codam-coding-college/MLX42), featuring `.ber` map validation and flood-fill pathfinding.

<p align="center">
  <img src="assets/preview.png" alt="so_long gameplay preview" />
</p>

## Features

- **2D tile rendering** with directional player sprites and PNG textures via MLX42
- **Map parser & validator** enforcing rectangular bounds, closed wall borders, valid tile characters, and required counts (`1` player, `1` exit, `>= 1` collectible)
- **Flood-fill solvability check** (`src/flood_fill.c`) verifying every collectible and the exit are reachable before the game launches
- **Live move counter** printed to `stdout` on every valid step; exit unlocks once all collectibles are picked up

## Controls

| Key | Action |
| :--- | :--- |
| `W` / `↑` | Move up |
| `S` / `↓` | Move down |
| `A` / `←` | Move left |
| `D` / `→` | Move right |
| `ESC` | Close window and exit |

## Map Format (`.ber`)

| Tile | Meaning |
| :---: | :--- |
| `1` | Wall |
| `0` | Empty floor |
| `P` | Player starting position |
| `C` | Collectible |
| `E` | Exit (activates once all `C` are collected) |

Sample valid and invalid maps live in `assets/maps/`.

## Prerequisites (Linux)

Requires `cmake` and GLFW development headers to build vendored `lib/MLX42`:

```bash
sudo apt install cmake libglfw3-dev
```

## Build & Usage

```bash
make                                   # build ./so_long
./so_long assets/maps/valids/<map>.ber # launch game
make clean                             # remove build/ and library objects
make fclean                            # remove build/, libraries, and so_long
```
