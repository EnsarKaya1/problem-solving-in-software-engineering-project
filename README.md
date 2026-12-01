# Problem Solving in Software Engineering – Project

A C++ console application that generates a random chessboard with queens and obstacles, then computes every square the queens can reach.

Developed as the term project for the **Problem Solving in Software Engineering** course (Software Engineering, 1st semester).

## Features

- **Create Board:** Generates a random `N x N` board (5 ≤ N ≤ 30) with
  - `q` queens (1 ≤ q ≤ 2N)
  - `x` obstacles (0 ≤ x ≤ N − q)

  and saves it to `input.txt`.
- **Show Output:** Reads `input.txt`, simulates queen moves in all 8 directions (stopping at board edges, obstacles, or other queens), and prints:
  - board size, number of queens and obstacles
  - queen and obstacle positions
  - total number of reachable squares and their coordinates
  - the final board

  The result is also written to `output.txt`.

### Board legend

| Symbol | Meaning |
|:------:|---------|
| `Q` | Queen |
| `X` | Obstacle |
| `0` | Empty / unreachable cell |
| `+` | Reachable cell |

## Concepts Used

- Dynamic 2D arrays (`new` / `delete[]`)
- Structs (`Point`)
- File I/O with `ifstream` / `ofstream`
- Random number generation
- Menu-driven program flow and input validation

## Build & Run

**Dev-C++:** Open `Project.dev` and press **F11** (Compile & Run).

**g++:**

```bash
g++ -std=c++11 Project.cpp -o Project
./Project
```

## Example Output

```
Board Size: 6x6
Number of Queens: 2
Number of Obstacles: 4
Total Reachable Squares: 20

+ 0 + 0 + 0
+ + 0 + + +
Q + + + Q X
+ X 0 + + +
+ 0 + 0 + X
X + 0 0 + 0
```

## Author

**Ensar Kaya** – [@EnsarKaya1](https://github.com/EnsarKaya1)
