# Rubik's Cube Solver

A 3x3 Rubik's cube solver in C++. The cube is modelled as a 3D array, and I solve it with DFS, BFS, IDDFS and IDA*. IDA* uses a corner pattern database as its heuristic, following Korf's approach.

## What's in here

- `RubiksCube.h`: abstract cube interface (18 moves, solved check, corner position and orientation)
- `RubiksCube3DArray.cpp`: cube stored as `char[6][3][3]`
- `dfsSolver.cpp`, `bfsSolver.cpp`, `IDDFSsolver.cpp`, `idaStarSolver.cpp`: the solvers
- `PatternDatabases/`: Lehmer code ranking, a nibble array and the corner pattern database

## Corner pattern database

The database stores, for every arrangement of the 8 corners, the minimum number of moves needed to solve just the corners. Since solving the whole cube also solves the corners, that number is a lower bound, so IDA* still finds optimal solutions.

- 8! × 3^7 = 88,179,840 corner states. The 8th twist is implied by the other seven.
- Each state is ranked to a unique index with a Lehmer code, using nPk tables computed at compile time.
- Distances are stored in 4 bits each, so the table is 42 MB.
- It is built with a BFS that scans the table level by level instead of keeping a queue. Corner moves are applied using move tables read off the cube itself, so the build never touches the 3D array.
- Building takes about 2 minutes in a Release build. After that the table is loaded from `corner.pdb`.

The number of states at each depth matches the known values for the corner group (max depth 11):

```
1  18          7   5,402,628
2  243         8   20,776,176
3  2,874       9   45,391,616
4  28,000      10  15,139,616
5  205,416     11  64,736
6  1,168,516
```

## Results

IDA* on random scrambles, with and without the corner heuristic (i7-1165G7, `-O2`):

| Scramble | Optimal solution | No heuristic | Corner database |
|---|---|---|---|
| 5 moves | 5 | 10.5M nodes, 0.56 s | 804 nodes, < 1 ms |
| 7 moves | 7 | 3.3B nodes, 185 s | 2,514 nodes, 0.05 s |
| 10 moves | 8 | not run | 289K nodes, 0.44 s |
| 12 moves | 12 | not run | about 6.5 min |

Every solution is checked by applying it to the scrambled cube.

## Building

CMake with C++23 (I used CLion with MinGW). Use a Release build if you are generating the database. The path to `corner.pdb` is set in `main.cpp`.

## Next steps

- Edge pattern databases (two groups of 7 edges, about 245 MB each), combined with `max(corner, edges)`
- A faster cube representation (bitboards), since reading corners from the 3D array is now the bottleneck

## Reference

Richard E. Korf, "Finding Optimal Solutions to Rubik's Cube Using Pattern Databases", AAAI-97, 1997.
