#include <stdio.h>
#include <stdlib.h>

static int allocation_count = 0;

void* tracked_malloc(size_t size, const char *file, int line) {
    void *ptr = malloc(size);
    if (ptr != NULL) {
        allocation_count++;
    }
    return ptr;
}

void tracked_free(void *ptr, const char *file, int line) {
    if (ptr != NULL) {
        free(ptr);
        allocation_count--;
    }
}
