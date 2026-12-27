/* 
 * memory_tracker.c
 * Official TA Tool: Shared Cross-Module Memory Counters (Strict C89)
 * * DO NOT MODIFY THIS FILE. TAs will overwrite it during grading.
 */

#include <stdio.h>
#include <stdlib.h>
#include "memory_tracker.h"

/* Shared global counters across all compiled .c modules */
static int malloc_count = 0;
static int free_count = 0;

void *track_malloc(size_t size, const char *file, int line) {
    void *ptr = malloc(size);
    if (ptr != NULL) {
        malloc_count++;
    } else {
        printf("[Memory Error] Allocation failed at %s:%d\n", file, line);
    }
    return ptr;
}

void track_free(void *ptr, const char *file, int line) {
    if (ptr != NULL) {
        free(ptr);
        free_count++;
    }
}

void print_memory_report(void) {
    printf("\n====================================\n");
    printf("[TA Auto-Grader] Memory Report\n");
    printf("Allocations (MALLOC) : %d\n", malloc_count);
    printf("Deallocations (FREE) : %d\n", free_count);
    if (malloc_count == free_count) {
        printf("Status: PASS (Zero Memory Leaks)\n");
    } else {
        printf("Status: FAIL (Memory Leak Detected!)\n");
    }
    printf("====================================\n");
}
