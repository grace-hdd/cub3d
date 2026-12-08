# explain/

One file per finished task of `PLAN.md`. Each explains how that task's code works and why.
Add a new file here when a task is merged (name it `<id>-<name>.md`).

| File | Task | Done by |
|---|---|---|
| [0.1-skeleton.md](0.1-skeleton.md) | Repo skeleton, Makefile, `.gitignore` | Abdullah |
| [0.2-get_next_line.md](0.2-get_next_line.md) | `get_next_line` | Abdullah |
| [0.3-structs.md](0.3-structs.md) | Header, includes and shared structs | Abdullah |
| [0.4-layout-and-cleanup.md](0.4-layout-and-cleanup.md) | Directory layout, `print_error`, `init_game`, `free_game` | Abdullah |
| [1.1-check-args.md](1.1-check-args.md) | Argument check | Abdullah |
| [1.2-read-file.md](1.2-read-file.md) | Read the file into lines | Abdullah |
| [1.3-textures.md](1.3-textures.md) | Parse `NO SO WE EA` | Abdullah |
| [1.4-colors.md](1.4-colors.md) | Parse `F` and `C` | Grace |
| [1.5-elements.md](1.5-elements.md) | Find the map start, require all 6 elements | Abdullah |
| [1.6-map.md](1.6-map.md) | Copy and validate the map grid | Grace |
| [1.7-cleanup.md](1.7-cleanup.md) | Parser review fixes | Grace |
| [2.1-player.md](2.1-player.md) | Find and validate the player spawn | Grace |
| [2.2-closed-map.md](2.2-closed-map.md) | Check the map is closed | Abdullah |
| [2.3-parsing-tests.md](2.3-parsing-tests.md) | Test maps and `tests/run_parsing.sh` | Abdullah |
| [3.1-window.md](3.1-window.md) | Window, image buffer, `put_pixel` | Abdullah |
| [3.2-background.md](3.2-background.md) | Draw floor and ceiling | Abdullah |
| [3.3-clean-exit.md](3.3-clean-exit.md) | ESC and red cross, clean exit | Abdullah |
| [4.1-player-view.md](4.1-player-view.md) | Set the player position, direction and camera plane | Grace |
| [4.2-dda.md](4.2-dda.md) | DDA: hit cell, side and perpendicular distance | Abdullah |
| [4.3-wall-rendering.md](4.3-wall-rendering.md) | Flat-colored wall slices | Grace |
| [5.1-textures-load.md](5.1-textures-load.md) | Load the 4 XPM textures | Abdullah |
| [5.2-texture-select.md](5.2-texture-select.md) | Choose the texture from the hit side | Abdullah |
| [5.3-textured-walls.md](5.3-textured-walls.md) | Textured wall columns (`wall_x`, `tex_x`, `tex_y` step) | Grace |
| [6.1-input-state.md](6.1-input-state.md) | Key state and the frame loop | Grace |
| [6.2-movement.md](6.2-movement.md) | W/A/S/D movement with a wall check | Grace |
| [6.3-rotation.md](6.3-rotation.md) | Rotate the view with the arrow keys | Grace |
| [6.4-frame-timing.md](6.4-frame-timing.md) | Frame timing with `gettimeofday` | Grace |
| [7.1-parser-to-game.md](7.1-parser-to-game.md) | Parser to game check; `copy_row` and `tex_pos` fixes | Grace |
| [7.2-bad-input.md](7.2-bad-input.md) | Bad-input tests; textures load before the window | Grace |
| [7.3-leaks-and-norm.md](7.3-leaks-and-norm.md) | Leak, norm and relink check | Grace |
| [7.4-window-behavior.md](7.4-window-behavior.md) | Focus loss clears held keys; minimize and resize | Grace |
| [9.1-collisions-and-minimap.md](9.1-collisions-and-minimap.md) | Bonus: `make bonus` rule, square wall collisions, scrolling minimap | Grace |
| [9.2-mouse-look.md](9.2-mouse-look.md) | Bonus: turn the view with the mouse | Grace |

Note about norminette: every file now carries the 42 header, and `norminette src inc libft` is clean with no exception (checked in 7.3). "Done by" matches the Progress table in `PLAN.md`.
