#include <stdio.h>
#include "memory_tracker.h"
#include "engine.h"

int process_movement(char **grid, int max_rows, int max_cols, int *x, int *y, char direction) {
    int next_x;
    int next_y;
    char next_tile;

    if (grid == NULL || x == NULL || y == NULL) {
        return 0;
    }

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

    if (next_x < 0 || next_x >= max_cols ||
        next_y < 0 || next_y >= max_rows) {
        return 0;
    }

    next_tile = grid[next_y][next_x];

    if (next_tile == '#') {
        return 0;
    }

    *x = next_x;
    *y = next_y;

    if (next_tile == 'E' || next_tile == 'M' || next_tile == 'S') {
        return 2;
    }

    return 1;
}
