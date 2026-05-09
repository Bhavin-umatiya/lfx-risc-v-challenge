"""
Conway's Game of Life - Terminal Visualization
LFX Mentorship Coding Challenge
Author: Bhavin Umatiya

Rules:
  1. Any live cell with 2 or 3 neighbors survives.
  2. Any dead cell with exactly 3 neighbors becomes alive.
  3. All other live cells die. All other dead cells stay dead.

Usage: python game_of_life.py
"""

import os
import time
import copy

# ---------- Configuration ----------
ROWS = 24
COLS = 50
GENERATIONS = 80
DELAY = 0.15

ALIVE = 1
DEAD = 0

# ---------- Grid ----------
grid = [[DEAD] * COLS for _ in range(ROWS)]


# ---------- Seed Patterns ----------

def seed_glider(r, c):
    """Classic glider spaceship"""
    coords = [(0, 1), (1, 2), (2, 0), (2, 1), (2, 2)]
    for dr, dc in coords:
        if 0 <= r + dr < ROWS and 0 <= c + dc < COLS:
            grid[r + dr][c + dc] = ALIVE


def seed_lwss(r, c):
    """Lightweight Spaceship"""
    coords = [
        (0, 1), (0, 4),
        (1, 0),
        (2, 0), (2, 4),
        (3, 0), (3, 1), (3, 2), (3, 3),
    ]
    for dr, dc in coords:
        if 0 <= r + dr < ROWS and 0 <= c + dc < COLS:
            grid[r + dr][c + dc] = ALIVE


def seed_pulsar(r, c):
    """Pulsar oscillator (period 3)"""
    offsets = [
        (0, 2), (0, 3), (0, 4), (0, 8), (0, 9), (0, 10),
        (2, 0), (2, 5), (2, 7), (2, 12),
        (3, 0), (3, 5), (3, 7), (3, 12),
        (4, 0), (4, 5), (4, 7), (4, 12),
        (5, 2), (5, 3), (5, 4), (5, 8), (5, 9), (5, 10),
        (7, 2), (7, 3), (7, 4), (7, 8), (7, 9), (7, 10),
        (8, 0), (8, 5), (8, 7), (8, 12),
        (9, 0), (9, 5), (9, 7), (9, 12),
        (10, 0), (10, 5), (10, 7), (10, 12),
        (12, 2), (12, 3), (12, 4), (12, 8), (12, 9), (12, 10),
    ]
    for dr, dc in offsets:
        if 0 <= r + dr < ROWS and 0 <= c + dc < COLS:
            grid[r + dr][c + dc] = ALIVE


# ---------- Core Logic ----------

def count_neighbors(r, c):
    """Count alive neighbors with toroidal wrapping"""
    count = 0
    for dr in (-1, 0, 1):
        for dc in (-1, 0, 1):
            if dr == 0 and dc == 0:
                continue
            nr = (r + dr) % ROWS
            nc = (c + dc) % COLS
            count += grid[nr][nc]
    return count


def next_generation():
    """Compute the next generation using Conway's rules"""
    global grid
    new_grid = [[DEAD] * COLS for _ in range(ROWS)]
    for r in range(ROWS):
        for c in range(COLS):
            n = count_neighbors(r, c)
            if grid[r][c] == ALIVE:
                new_grid[r][c] = ALIVE if n in (2, 3) else DEAD
            else:
                new_grid[r][c] = ALIVE if n == 3 else DEAD
    grid = new_grid


def count_alive():
    return sum(cell for row in grid for cell in row)


# ---------- Display ----------

def print_grid(gen):
    """Render the grid with Unicode box-drawing characters"""
    os.system("cls" if os.name == "nt" else "clear")

    top = "+" + "==" * COLS + "+"
    sep = "+" + "--" * COLS + "+"

    print(top)
    title = f"|  Conway's Game of Life  |  Gen: {gen:3d}  |  Alive: {count_alive():4d}"
    print(f"{title:<{COLS * 2 + 1}}|")
    print(sep)

    for r in range(ROWS):
        row_str = "|"
        for c in range(COLS):
            if grid[r][c] == ALIVE:
                row_str += "##"    # Alive cell
            else:
                row_str += " ."    # Dead cell
        row_str += "|"
        print(row_str)

    print(top)
    print("  Author: Bhavin Umatiya  |  LFX Mentorship  |  RISC-V International")


# ---------- Main ----------

def main():
    # Seed patterns
    seed_glider(1, 1)
    seed_glider(1, 10)
    seed_lwss(5, 20)
    seed_pulsar(5, 33)

    # Run simulation
    for gen in range(GENERATIONS):
        print_grid(gen)
        time.sleep(DELAY)
        next_generation()

    print(f"\nSimulation complete ({GENERATIONS} generations).")


if __name__ == "__main__":
    main()
