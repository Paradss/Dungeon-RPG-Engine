#include <stdio.h>
#include "memory_tracker.h"

/* Mengembalikan 0 jika terblokir, 1 jika jalan normal, 2 jika menyentuh E atau M */
int process_movement(char **grid, int max_rows, int max_cols, int *x, int *y, char direction) {
    int next_x;
    int next_y;

    next_x = *x;
    next_y = *y;

    if (direction == 'w' || direction == 'W') {
        next_y--;
    } else if (direction == 's' || direction == 'S') {
        next_y++;
    } else if (direction == 'a' || direction == 'A') {
        next_x--;
    } else if (direction == 'd' || direction == 'D') {
        next_x++;
    } else {
        return 0;
    }

    if (next_x < 0 || next_x >= max_cols || next_y < 0 || next_y >= max_rows) {
        return 0;
    }

    if (grid[next_y][next_x] == '#') {
        return 0;
    }

    if (grid[next_y][next_x] == 'E' || grid[next_y][next_x] == 'M') {
        *x = next_x;
        *y = next_y;
        return 2;
    }

    *x = next_x;
    *y = next_y;
    return 1;
}