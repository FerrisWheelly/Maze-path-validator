# Maze Path Validator (C++)

ECE365 course project, Group 09.

A command-line program that reads a square maze and a path from two files, and checks whether the path leads from the top-left cell to the bottom-right cell without breaking any rule.

## Input files

**Maze:** an N × N grid, one row per line, values separated by commas. `1` is an open cell and `0` is a wall. The start cell (top-left) must be `1`.

```
1,1,0
0,1,0
0,1,1
```

**Path:** a single line of moves separated by commas or spaces.

| Value | Meaning |
|---|---|
| 1 | up |
| 2 | right |
| 3 | down |
| 4 | left |
| 0 | end of path |

```
2,3,3,2,0
```

## Rules for a valid path

- It starts at the top-left cell and finishes at the bottom-right cell.
- It stays inside the maze and never enters a wall.
- It never visits the same cell twice.
- After the first `0`, only `0`s may follow.
- After reaching the destination, no further moves are allowed.

A path with no closing `0` is accepted if it ends at the destination.

## Build and run

```bash
g++ -std=c++17 -o maze_validator src/*.cpp
./maze_validator examples/maze.txt examples/path_valid.txt
```

Output:

```
Maze 
1 1 0 
0 1 0 
0 1 1 
path
2 3 3 2 0 
Path is valid
```

## Examples

All use `examples/maze.txt`.

| Path file | Moves | Result |
|---|---|---|
| `path_valid.txt` | `2,3,3,2,0` | Path is valid |
| `path_wall.txt` | `3,0` | Path hit a wall at (1,0) |
| `path_out_of_bounds.txt` | `1,0` | Path went out of bounds |
| `path_overlap.txt` | `2,4,0` | Path overlapped at (0,0) |
| `path_stops_early.txt` | `2,3,0` | Path ended at (1,1) instead of destination |
| `path_move_after_zero.txt` | `2,0,3` | Invalid path format |

Positions are given as (row, column), counting from 0.

## Source files

| File | Contents |
|---|---|
| `src/main.cpp` | Command-line entry point |
| `src/PROJECT_H.h` | Class declarations |
| `src/D2_maze.cpp` | Loads and displays the maze |
| `src/D1_path.cpp` | Loads, displays and format-checks the path |
| `src/pathtravel.cpp` | Walks the path through the maze |
| `src/D2_point.cpp` | A point (x, y) class, not used by the current program |

## Known limitations

- Text that is not a number ends the reading of the path line, so anything after it is ignored.
- Maze values such as `1x` or `1.9` are read as `1`.
- A maze file with Windows line endings and a trailing blank line is rejected.
- The program exits with status 0 even when it reports an error.
