#include <stdio.h>
#include <stdlib.h>
#include "memory_tracker.h"

static int active_allocations = 0;

void *tracked_malloc(size_t size, const char *file, int line)
{
    void *ptr;

    ptr = malloc(size);
    if (ptr != NULL) {
        active_allocations++;
    } else {
        fprintf(stderr, "Memory allocation failed at %s:%d\n", file, line);
    }
    return ptr;
}

void tracked_free(void *ptr, const char *file, int line)
{
    if (ptr != NULL) {
        free(ptr);
        active_allocations--;
        if (active_allocations < 0) {
            fprintf(stderr, "Memory tracker error at %s:%d\n", file, line);
            active_allocations = 0;
        }
    }
}

int memory_tracker_active_count(void)
{
    return active_allocations;
}
