#include <stdio.h>
#include "memory_tracker.h"
#include "engine.h"

int process_movement(char **grid, int max_rows, int max_cols, int *x, int *y, char direction) {
    /* char **grid is pointer to pointer for the 2d map grid */
    /* max_rows and max_cols for giving barrier number to the player */
    /* *x and *y is for geting the addres of x and y, for changing their value */
    /* char direction is for give the system know witch value should be edit (-, +) */
    int next_x;
    int next_y;
    char next_tile;

    if (grid == NULL || x == NULL || y == NULL) {
        return 0;
    }
    /* this is null checker, if there is a null in a pointer it will stop */

    next_x = *x;
    next_y = *y;
    /* copying current value from x and y to next_x and next_y */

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
    /* main system, WASD only if there other input will be return 0 */

    if (next_x < 0 || next_x >= max_cols ||
        next_y < 0 || next_y >= max_rows) {
        return 0;
    }
    /* border checker, if next is under 0 or over the max cols/rows it will return 0 */

    next_tile = grid[next_y][next_x];
    /* get tile of next_x and next_y */

    if (next_tile == '#') {
        return 0;
    }
    /* wall checker, if # will be return 0 */

    *x = next_x;
    *y = next_y;
    /* copying back next_x/y to y and x */

    if (next_tile == 'E' || next_tile == 'M' || next_tile == 'S') {
        return 2;
    }
    /* special for E, M, S will be return 2 */

    return 1;
    /* other normal move will be return 1 */
}
