*This project has been created as part of the 42 curriculum by dcresce, jturrel.*

# cub3D

## Description

A C raycasting project built with MiniLibX and libft. Explore textured 3D
environments generated from 2D maps, with wall collisions, keyboard movement,
and a minimap that tracks explored tiles.

The goal is to build a first-person maze renderer while learning raycasting,
graphics programming, event handling, scene parsing, and resource management in C.

## Instructions

### Build and run

The project targets Linux with an X11 display. It requires GCC, Make, and the
X11, Xext, Xrandr, and BSD development libraries. MiniLibX and libft are included
in the repository and built by the main Makefile.

On Debian or Ubuntu:

```sh
sudo apt-get install build-essential libx11-dev libxext-dev libxrandr-dev libbsd-dev
```

From the repository root:

```sh
make
./cub3D maps/game/minotaurs_maze.cub
```

Pass exactly one `.cub` scene file. Run from the repository root so the relative
texture paths in the supplied scenes resolve correctly. A graphical X11 session
is required to open the window.

Other scenes to explore:

```sh
./cub3D maps/game/haunted_catacombs.cub
./cub3D maps/game/pillar_arena.cub
./cub3D maps/low_map.cub
./cub3D maps/high_map.cub
./cub3D maps/horror.cub
```

## Controls

| Key | Action |
| --- | --- |
| W / S | Move forward / backward |
| A / D | Strafe left / right |
| Left / Right arrows | Turn left / right |
| M | Toggle the exploration minimap; movement pauses while it is open |
| Escape or window close button | Exit |

The default window size is 1920 × 1080. Change `DEFAULT_W` and `DEFAULT_H` in
`inc/mlx_init.h` and rebuild to use another size.

## Scene format

A scene defines four directional wall textures, floor and ceiling colors, then
the map. For example:

```text
NO ./textures/High/NO_raccord_512.xpm
SO ./textures/High/SO_raccord_512.xpm
WE ./textures/High/WE_raccord_512.xpm
EA ./textures/High/EA_raccord_512.xpm

F 120,89,29
C 125,215,199

11111
1N001
10001
11111
```

- Supply each of `NO`, `SO`, `WE`, `EA`, `F`, and `C` once, before the map.
- Textures must be readable `.xpm` files. Relative paths resolve from the
  process's working directory.
- Colors are three comma-separated RGB components, each from 0 to 255.
- `1` is a wall and `0` is walkable floor.
- Exactly one `N`, `S`, `E`, or `W` marks the player spawn and initial direction.
- Spaces represent void. Every walkable area, including disconnected rooms,
  must be enclosed by walls and must not touch void or the map boundary.
- Uneven row lengths are supported when the enclosure rules are satisfied.

`maps/game/` contains complete playable scenes. `maps/valid/` and
`maps/invalid/` contain map validation fixtures; map-only fixtures need texture
and color definitions before they can be used as standalone scenes.

## Make targets

| Command | Purpose |
| --- | --- |
| `make` | Build `cub3D` and its bundled libraries |
| `make clean` | Remove object files |
| `make fclean` | Remove object files, the executable, and library build outputs |
| `make re` | Clean and rebuild |
| `make valgrind MAP=maps/game/minotaurs_maze.cub` | Run with Valgrind and the bundled MiniLibX suppressions |

Install Valgrind separately to use the last target. Always provide `MAP`: the
Makefile's default, `maps/test.cub`, is not included.

## Project layout

| Path | Contents |
| --- | --- |
| `src/parsing/` | Scene loading, configuration, and map validation |
| `src/raycasting/` | DDA ray traversal, projection, and textured wall rendering |
| `src/mlx/` | Window setup, input, movement, and rendering loop |
| `src/minimap/` | Exploration tracking and minimap rendering |
| `src/cleaning/` | Resource cleanup and error handling |
| `inc/` | Shared structures, constants, and function declarations |
| `maps/` | Playable scenes and validation fixtures |
| `textures/` | XPM wall textures |
| `libft/`, `minilibx/` | Bundled supporting libraries |

## Resources

- [Lode Vandevenne's Raycasting Tutorial](https://lodev.org/cgtutor/raycasting.html)
  explains camera planes, DDA grid traversal, wall projection, and texture mapping.
- [MiniLibX for Linux](https://github.com/42Paris/minilibx-linux) provides the
  graphics library source, build requirements, and API manual pages. The bundled
  documentation is also available in `minilibx/README.md` and `minilibx/man/`.
- [Super Fast Ray Casting in Tiled Worlds using DDA — javidx9](https://www.youtube.com/watch?v=NbSee-XM7WA)
- [Raycasting — xtiog](https://xtiog.github.io/dgx/passetemps/tech_raycasting_fr.html)
- [Wolfenstein 3D Raycasting in C — Tim Wheeler](https://timallanwheeler.com/blog/2023/04/01/wolfenstein-3d-raycasting-in-c/)
- [Doom / Wolfenstein Raycasting — Guy Grave](https://guy-grave.developpez.com/tutoriels/jeux/doom-wolfenstein-raycasting/)
- [Raycast: intersection management — ESIEE](https://perso.esiee.fr/~buzerl/sphinx_IMA/80%20raycast/raycast.html#gestion-des-intersections)
- [Raycasting lecture notes — Université Paris Diderot (PDF)](https://yunes.informatique.univ-paris-diderot.fr/wp-content/uploads/cours/INFOGRAPHIE/08-Raycasting.pdf)

### Use of AI

The authors used AI to explore testing in greater depth and identify problems
that had not been detected previously.

AI was also used to improve the writing of this README.
