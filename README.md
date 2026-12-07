*This project has been created as part of the 42 curriculum by grhaddad, abdunass.*

# cub3D

## Description

cub3D is a small first-person 3D view of a maze, drawn with raycasting, the
technique used by early 1990s shooters. The program reads a scene file
(`.cub`), checks it, and opens a window where the player can walk around the
map. Walls show a different texture depending on which way they face
(north, south, east or west). The floor and the ceiling each have one flat color.

The project has two main parts:

- **Parsing.** The program reads the `.cub` file and checks every line. It
  rejects anything wrong (missing or duplicate elements, bad colors, a
  texture that cannot be opened, unknown characters, zero or several players,
  a map that is not closed by walls) with `Error` and a message.
- **Rendering.** Each frame casts one ray per screen column. A DDA
  (Digital Differential Analysis) loop steps the ray from grid cell to grid
  cell until it hits a wall. The perpendicular distance to that wall gives the
  height of the slice, so the walls are not bent by a fisheye effect. The
  slice is then filled with the right column of the wall's texture.

Movement is based on the time between frames (`gettimeofday`), so the
player moves at the same speed on a fast machine and a slow one. The player
cannot walk through walls.

## Instructions

### Requirements

Linux with X11 (`libx11-dev`, `libxext-dev`), `cc` and `make`. MiniLibX is
included in `minilibx-linux/` and is built by the Makefile.

### Build

```sh
make        # builds libft, MiniLibX and cub3D
make clean  # removes object files
make fclean # also removes cub3D and libft.a
make re     # fclean + all
```

### Run

```sh
./cub3D maps/haunted_school.cub
```

### Controls

| Key | Action |
|---|---|
| `W` / `S` | move forward / backward |
| `A` / `D` | move left / right |
| `←` / `→` | turn left / right |
| `ESC` or the window's close button | quit |

### Scene file format

```
NO ./path/to/north.xpm
SO ./path/to/south.xpm
WE ./path/to/west.xpm
EA ./path/to/east.xpm

F 220,100,0
C 225,30,0

111111
100101
1000N1
111111
```

- The six elements (`NO`, `SO`, `WE`, `EA`, `F`, `C`) can come in any order and
  can be separated by empty lines. Each must appear exactly once, before the
  map.
- Textures must be `.xpm` files that can be opened.
- Colors are `R,G,B` with each value from 0 to 255. Spaces are not allowed
  inside a color.
- The map is the last thing in the file. It may only contain `0` (empty
  floor), `1` (wall), one player start `N`/`S`/`E`/`W` (the letter is the
  direction the player faces), and spaces. Every floor cell and the player cell
  must be closed in by walls. Empty lines inside the map are not allowed.

### Tests

```sh
tests/run_parsing.sh
```

This builds the parser with AddressSanitizer and runs every map in
`tests/maps/valid/` (must be accepted) and `tests/maps/invalid/` (must print
`Error` and exit with 1). It also tests bad arguments and a generated
1000×1000 map. The maps in `tests/maps/invalid_load/` have broken textures and
need a display.

## Resources

- [Lode's Computer Graphics Tutorial – Raycasting](https://lodev.org/cgtutor/raycasting.html):
  the DDA loop, camera plane and textured walls are based on this.
- [MiniLibX documentation (42 Docs)](https://harm-smits.github.io/42docs/libs/minilibx):
  windows, images, hooks and events.
- [A Digital Differential Analysis (DDA) algorithm, Wikipedia](https://en.wikipedia.org/wiki/Digital_differential_analyzer_(graphics_algorithm))
- `man` pages for `open`, `read`, `close`, `gettimeofday` and `math.h`.
- The X11 `XFocusOut` event, used to release held keys when the window loses
  focus.

### How AI was used

We used Claude (Anthropic) as an assistant during the project:

- **Planning.** We split the work into small tasks in `PLAN.md` with clear
  "done when" checks, and kept it up to date.
- **Tests.** AI helped write test maps
- **Hard concepts.** AI explained the ideas we found hard, such as the DDA
  loop, the camera plane and the perpendicular wall distance, until we could
  explain them ourselves.

We wrote, read and tested all the code that is in the project ourselves, and
each of us can explain every part of it.
