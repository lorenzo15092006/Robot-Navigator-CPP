# ROBOT NAVIGATOR

A C++ maze-solving and benchmarking project that compares a deterministic **Wavefront (BFS)** pathfinding robot against a **Random Walk** robot in a 9x9 grid maze (maze dimension can be modified).

## Features

* **Object-Oriented Design:** abstract `Robot` base class with polymorphic `move()` behavior.

* **8-Directional Movement:** robots can move both orthogonally and diagonally.

* **Two Navigation Algorithms:**

  * `WavefrontRobot`: computes a distance map from all exits using Breadth-First Search (BFS) and follows the shortest path;

  * `RandomRobot`: explores the maze by picking random valid adjacent cells until an exit is reached.

* **Performance Benchmarking:** measures move count and execution time (in microseconds) for both robots.

* **Statistical Analysis:** computes minimum, maximum, mean, median, variance and standard deviation across multiple runs (the number is decided by the user) of `RandomRobot`.

* **Input Validation:** verifies maze dimensions, valid characters, start/exit presence, and detects trapped or inescapable mazes.

## Project Structure

```
Robot_Navigator/
├── CMakeLists.txt
├── include/
│   ├── Coordinates.h
│   ├── Maze.h
│   ├── Robot.h
│   ├── RandomRobot.h
│   ├── WavefrontRobot.h
│   ├── Stats.h
│   └── Stats.hpp
└── src/
    ├── Coordinates.cpp
    ├── Maze.cpp
    ├── Robot.cpp
    ├── RandomRobot.cpp
    ├── WavefrontRobot.cpp
    └── main.cpp
```

## Build & Run (Linux)

1. **Build the project:**

   ```
   mkdir build && cd build
   cmake ..
   make
   ```

2. **Run the executable:**

   ```
   ./main
   ```

When prompted, enter the path to your maze file and the number of escape attempts for `RandomRobot`.

## Maze File Format

The maze must be a **9x9** text file using the following characters (you can chose the grid dimensions by modifing static constexpr int dim in Maze.h):

| Character | Meaning | 
| ----- | ----- | 
| `*` | Wall | 
| ` ` (space) | Free cell | 
| `S` | Start position (must appear exactly once) | 
| `E` | Exit position (at least one required) | 

### Some examples

```
1. Standard             2. Multiple exits       3. Diagonal path
*********               *E*******               *********
*S  *   *               *   *   *               *S*******
* * * * *               *** * * *               ** ******
* *   * *               *   * * *               *** *****
* ***** *               * S *   *               **** ****
*       *               * ***** *               ***** ***
*** *** *               *       *               ****** **
*     *E*               *     *E*               *******E*
*********               ****E****               *********

4. Spiral               5. Inescapable          6. Trapped Start
*********               *********               *********
*S      *               *S  *   *               *S*     *
******* *               *   * * *               *** *** *
*     * *               * * * * *               *   *   *
* *** * *               *********               * *** * *
* *E  * *               * *   * *               *     * *
* ***** *               * *** * *               * ***** *
*       *               *     *E*               *      E*
*********               *********               *********

```

## Output

Running the compiled executable on the first example maze above with `1000` runs for `RandomRobot` produces an output like the following:

```
$ ./main

____________________ROBOT ESCAPE MAZE____________________________________________________________

Please insert the maze file name: maze.txt
Please insert how many times RandomRobot should try to escape the maze: 1000

_________________________________________________________________________________________________

MAZE: maze.txt
Start position: (1, 1)

__________WavefrontRobot is escaping the maze..._________________________________________________

WavefrontRobot reached the exit in 34.218 microseconds after 10 moves.

__________RandomRobot is escaping the maze...____________________________________________________

RandomRobot reached the exit 1000 times. These are its statistical data:

MOVES STATISTICS------------------------------------------------
Minimum moves:              22
Maximum moves:              1648
Mean moves:                 284.73
Median moves:               215.5
Variance of moves:          56127.3
Standard dev. of moves:     236.912

TIME STATISTICS-------------------------------------------------
Minimum time:               3.412 microseconds
Maximum time:               248.65 microseconds
Mean time:                  42.8154 microseconds
Median time:                32.48 microseconds
Variance of time:           1268.21 microseconds^2
Standard dev. of time:      35.6119 microseconds
----------------------------------------------------------------
```