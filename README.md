##week 2



https://github.com/user-attachments/assets/6a0d2b15-7d5b-4391-a3a0-051ece48dd2c




# Week 1 — Physarum Engine Sandbox

## What I changed

In `main.cpp`:

- Reduced grid from `1024 x 1024` to `16 x 16`.
- Replaced the diagonal `if (x == y)` test with a centered 8x8 block:
  - `startX = startY = (16 - 8) / 2 = 4`
  - `endX   = endY   = 4 + 8 = 12`
  - The two `for` loops now iterate `y in [4, 12)` and `x in [4, 12)`, calling `setTrail(trailGrid, x, y, 1.0f)` for each cell.
- Replaced the two probe `std::cout` lines with a nested loop that prints the entire 16x16 trail grid via `getTrail`, one row per line.
- Also zero-initialized the heap arrays (`new T[N]()`) so unwritten cells reliably read as `0`.

## Build and run

```bash
cmake -S . -B build
cmake --build build
.\build\PhysarumEngine.exe        # Windows (MinGW)
./build/PhysarumEngine            # macOS / Linux
```

## Program output

```
Initializing Memory for Physarum Engine...
Memory Allocated Successfully
Trail Grid (16x16):
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 1 1 1 1 1 1 1 1 0 0 0 0
0 0 0 0 1 1 1 1 1 1 1 1 0 0 0 0
0 0 0 0 1 1 1 1 1 1 1 1 0 0 0 0
0 0 0 0 1 1 1 1 1 1 1 1 0 0 0 0
0 0 0 0 1 1 1 1 1 1 1 1 0 0 0 0
0 0 0 0 1 1 1 1 1 1 1 1 0 0 0 0
0 0 0 0 1 1 1 1 1 1 1 1 0 0 0 0
0 0 0 0 1 1 1 1 1 1 1 1 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
Memory freed. Engine shutdown.
```

A solid 8x8 block of `1.0f` spans rows 4-11 and columns 4-11 of the 16x16 grid.

## Screenshot

![Terminal output](screenshot.png)
