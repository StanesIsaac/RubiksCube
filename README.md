# Rubik's Cube Solver

Optimal 3x3 solver in C++: IDA* with a corner pattern database, following Korf (1997).

**7-move scramble: 3.3 billion nodes and 185 s without the database, 2,514 nodes and 0.05 s with it.**

## Highlights

- DFS, BFS, IDDFS and IDA* behind one abstract cube interface
- All 88,179,840 corner states ranked with Lehmer codes into a 42 MB table (4 bits per state)
- Table filled by a BFS that scans the table itself, so no queue: about 2 min to build, 0.2 s to load
- Verified: depth counts match the known corner distribution (max 11), and every solution is replayed on the cube

## Results

Solutions are optimal. i7-1165G7, `-O2`.

| Scramble | No heuristic | Corner database |
|---|---|---|
| 5 moves | 10.5M nodes, 0.56 s | 804 nodes, < 1 ms |
| 7 moves | 3.3B nodes, 185 s | 2,514 nodes, 0.05 s |
| 10 moves | not run | 289K nodes, 0.44 s |
| 12 moves | not run | ~6.5 min |

## Build

CMake, C++23. Generate the table with a Release build. The path to `corner.pdb` is set in `main.cpp`.

## Next

- Edge pattern databases (two groups of 7 edges), combined with `max(corner, edges)`
- Bitboard cube for faster corner reads, now the bottleneck

## Reference

Richard E. Korf, "Finding Optimal Solutions to Rubik's Cube Using Pattern Databases", AAAI-97.
