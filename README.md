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

The example map `maps/minecraft.cub` is an underground dungeon in a blocky
voxel style: four rooms with pillars, joined by corridors, with cobblestone,
mossy cobblestone, stone brick and mossy stone brick walls. The textures were
made for this project (16 x 16 pixel art, scaled to 128 x 128).
`maps/minecraft_big.cub` is a bigger dungeon (58 x 32): 13 rooms joined by
winding corridors, with an irregular outline (spaces outside the walls).

## Instructions

### Requirements

Linux with X11 (`libx11-dev`, `libxext-dev`), `cc` and `make`. MiniLibX is
included in `minilibx-linux/` and is built by the Makefile.

### Build

```sh
make        # buwilds libft, MiniLibX and cub3D
make clean  # removes object files
make fclean # also removes cub3D and libft.a
make re     # fclean + all
make bonus  # builds cub3D with the bonus part (see below)
```

### Run

```sh
./cub3D maps/minecraft.cub       # small dungeon
./cub3D maps/minecraft_big.cub   # big dungeon (best with make bonus: minimap)
./cub3D maps/doors.cub           # small dungeon with doors (make bonus only)
./cub3D maps/torches.cub         # doors and animated torches (make bonus only)
./cub3D maps/treasure.cub        # find the 8 gems: everything above (make bonus only)
./cub3D maps/dungeon.cub         # the full game: 6 areas, 8 doors, 12 gems (make bonus only)
```

### Controls

| Key | Action |
|---|---|
| `W` / `S` | move forward / backward |
| `A` / `D` | move left / right |
| `←` / `→` | turn left / right |
| `E` (bonus) | open / close the door in front of you |
| `ESC` or the window's close button | quit |

With `make bonus`, moving the mouse left or right also turns the view, and a
minimap in the top-left corner shows the map around the player (see Bonus
below). Click in the window if the mouse does not turn the view yet.

### Bonus

`make bonus` builds the same `cub3D` binary with the bonus part; `make` goes
back to the mandatory one. The bonus-only files (`*_bonus.c` / `*_bonus.h`)
live in `bonus/`, with the same layout as `src/` and `inc/`; everything else
is shared with the mandatory part. Done so far:

- **Wall collisions.** The player is a small square (0.2 from its center to
  each side). A move is refused if any corner of that square would be inside
  a wall, so the player cannot clip into the corner where two walls meet.
  Each axis is checked on its own, so walking into a wall at an angle slides
  along it.
- **Minimap.** A square in the top-left corner shows the map around the
  player, who stays in the middle as a red dot with a line pointing where they
  look. The map scrolls under them, so it works for maps of any size.
- **Mouse look.** Moving the mouse sideways turns the view. While the window
  has the focus, the cursor is hidden and put back in the middle every
  frame, so it stays in the window and turning never stops at the edge of
  the screen. Switching to another window gives the cursor back; clicking
  in the game takes it again.
- **Doors.** A `D` in the map is a closed door: it looks like a wooden door
  (`textures/minecraft/door.xpm`) and blocks both the view and the player.
  `E` opens the first door in front of you, up to 1.5 cells away; `E` again
  closes it, unless you are standing in the doorway. A door must have a wall
  on two opposite sides (left and right, or above and below). The mandatory
  build rejects `D` like any other unknown character.
- **Animated sprites.** A `T` in the map is a torch: a burning brazier
  standing in the middle of a floor cell, with a flame that flickers
  (4 frames, `textures/minecraft/torch_0.xpm` to `torch_3.xpm`). Torches
  are hidden behind walls, drawn far to near, and block the player but not
  the view. Like `D`, the mandatory build rejects `T`.
- **More sprites and collectibles.** `B` is a barrel and `P` a stone pillar
  (still pictures that block the player). `G` is a spinning gem: walk over
  it to pick it up. A counter under the minimap shows `Gems: 3 / 8`, then
  `All gems found!`. On the minimap, torches are orange, gems cyan, barrels
  and pillars purple.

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
  With `make bonus`, the map may also contain `D` (a door), `T` (a torch),
  `G` (a gem), `B` (a barrel) and `P` (a pillar), see Bonus.

### Tests

`maps/valid/` and `maps/invalid/` hold a few example maps to try by hand:

```sh
./cub3D maps/valid/irregular_nsew.cub   # opens the game
./cub3D maps/invalid/hole_in_wall.cub   # Error + "the map is not closed by walls"
```

Every map in `maps/invalid/` must print `Error` and a message, then exit
with 1.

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
- **Tests.** AI helped write test maps.
- **Hard concepts.** AI explained the ideas we found hard, such as the DDA
  loop, the camera plane and the perpendicular wall distance, until we could
  explain them ourselves.

We read and tested all the code that is in the project ourselves, and each
of us can explain every part of it.
