/*
 * Conway's Game of Life - Terminal Visualization
 * LFX Mentorship Coding Challenge
 * Author: Bhavin Umatiya
 *
 * Compiles on: x86_64, ARM, RISC-V (gcc -o game_of_life game_of_life.c)
 * Cross-compile for RISC-V:
 *   riscv64-unknown-elf-gcc -o game_of_life game_of_life.c
 *
 * Rules:
 *   1. Any live cell with 2 or 3 neighbors survives.
 *   2. Any dead cell with exactly 3 neighbors becomes alive.
 *   3. All other live cells die. All other dead cells stay dead.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#define CLEAR_SCREEN() system("cls")
#define SLEEP_MS(ms)   Sleep(ms)
#else
#include <unistd.h>
#define CLEAR_SCREEN() printf("\033[H\033[J")
#define SLEEP_MS(ms)   usleep((ms) * 1000)
#endif

/* ---------- Configuration ---------- */
#define ROWS       24
#define COLS       60
#define GENERATIONS 100
#define DELAY_MS   150

#define ALIVE 1
#define DEAD  0

/* Unicode block for alive cells, dot for dead */
#define ALIVE_CHAR "\xe2\x96\x88"   /* █ Full block (UTF-8) */
#define DEAD_CHAR  "\xc2\xb7"       /* · Middle dot  (UTF-8) */

/* ---------- Grid ---------- */
static int grid[ROWS][COLS];
static int next_grid[ROWS][COLS];

/* ---------- Seed Patterns ---------- */

/* Glider: a classic spaceship */
static void seed_glider(int r, int c)
{
    grid[r + 0][c + 1] = ALIVE;
    grid[r + 1][c + 2] = ALIVE;
    grid[r + 2][c + 0] = ALIVE;
    grid[r + 2][c + 1] = ALIVE;
    grid[r + 2][c + 2] = ALIVE;
}

/* Lightweight Spaceship (LWSS) */
static void seed_lwss(int r, int c)
{
    grid[r + 0][c + 1] = ALIVE;
    grid[r + 0][c + 4] = ALIVE;
    grid[r + 1][c + 0] = ALIVE;
    grid[r + 2][c + 0] = ALIVE;
    grid[r + 2][c + 4] = ALIVE;
    grid[r + 3][c + 0] = ALIVE;
    grid[r + 3][c + 1] = ALIVE;
    grid[r + 3][c + 2] = ALIVE;
    grid[r + 3][c + 3] = ALIVE;
}

/* Pulsar: an oscillator with period 3 */
static void seed_pulsar(int r, int c)
{
    /* Top-left quadrant pattern (mirrored in all 4 quadrants) */
    static const int offsets[][2] = {
        {0,2},{0,3},{0,4}, {0,8},{0,9},{0,10},
        {2,0},{2,5},{2,7},{2,12},
        {3,0},{3,5},{3,7},{3,12},
        {4,0},{4,5},{4,7},{4,12},
        {5,2},{5,3},{5,4}, {5,8},{5,9},{5,10},
        {7,2},{7,3},{7,4}, {7,8},{7,9},{7,10},
        {8,0},{8,5},{8,7},{8,12},
        {9,0},{9,5},{9,7},{9,12},
        {10,0},{10,5},{10,7},{10,12},
        {12,2},{12,3},{12,4}, {12,8},{12,9},{12,10},
    };
    int n = sizeof(offsets) / sizeof(offsets[0]);
    for (int i = 0; i < n; i++)
        grid[r + offsets[i][0]][c + offsets[i][1]] = ALIVE;
}

/* ---------- Core Logic ---------- */

static int count_neighbors(int r, int c)
{
    int count = 0;
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) continue;
            int nr = (r + dr + ROWS) % ROWS;   /* Toroidal wrap */
            int nc = (c + dc + COLS) % COLS;
            count += grid[nr][nc];
        }
    }
    return count;
}

static void compute_next_generation(void)
{
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int neighbors = count_neighbors(r, c);
            if (grid[r][c] == ALIVE)
                next_grid[r][c] = (neighbors == 2 || neighbors == 3) ? ALIVE : DEAD;
            else
                next_grid[r][c] = (neighbors == 3) ? ALIVE : DEAD;
        }
    }
    memcpy(grid, next_grid, sizeof(grid));
}

static int count_alive(void)
{
    int total = 0;
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            total += grid[r][c];
    return total;
}

/* ---------- Display ---------- */

static void print_grid(int gen)
{
    CLEAR_SCREEN();

    /* Header */
    printf("╔");
    for (int c = 0; c < COLS; c++) printf("══");
    printf("╗\n");

    /* Title bar */
    printf("║  Conway's Game of Life   |  Gen: %3d  |  Alive: %4d  ",
           gen, count_alive());
    /* Pad remaining space */
    int title_len = 56;
    for (int i = title_len; i < COLS * 2; i++) printf(" ");
    printf("║\n");

    /* Separator */
    printf("╠");
    for (int c = 0; c < COLS; c++) printf("══");
    printf("╣\n");

    /* Grid */
    for (int r = 0; r < ROWS; r++) {
        printf("║");
        for (int c = 0; c < COLS; c++) {
            if (grid[r][c] == ALIVE)
                printf("\033[92m" ALIVE_CHAR "\033[0m ");  /* Green alive */
            else
                printf("\033[90m" DEAD_CHAR "\033[0m ");   /* Gray dead */
        }
        printf("║\n");
    }

    /* Footer */
    printf("╚");
    for (int c = 0; c < COLS; c++) printf("══");
    printf("╝\n");

    printf("  Author: Bhavin Umatiya  |  LFX Mentorship Challenge  |  RISC-V International\n");
}

/* ---------- Main ---------- */

int main(void)
{
    /* Clear the grid */
    memset(grid, DEAD, sizeof(grid));

    /* Seed multiple patterns for a rich visualization */
    seed_glider(1, 1);
    seed_glider(1, 10);
    seed_lwss(5, 20);
    seed_pulsar(5, 35);

    /* Run simulation */
    for (int gen = 0; gen < GENERATIONS; gen++) {
        print_grid(gen);
        SLEEP_MS(DELAY_MS);
        compute_next_generation();
    }

    printf("\nSimulation complete (%d generations).\n", GENERATIONS);
    return 0;
}
