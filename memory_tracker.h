/* 
 * memory_tracker.h
 * Official TA Tool: Memory Leak Detector for C89 Final Project
 * Usage:
 *   1. Add memory_tracker.h and memory_tracker.c to your project.
 *   2. Include "memory_tracker.h" in ALL .c files.
 *   3. Use MALLOC(size) and FREE(ptr) instead of malloc() and free().
 *   4. Call print_memory_report() right before main() returns.
 *   * DO NOT MODIFY THIS FILE. TAs will overwrite it during grading.
 */

#ifndef MEMORY_TRACKER_H
#define MEMORY_TRACKER_H

#include <stddef.h>

void *track_malloc(size_t size, const char *file, int line);
void track_free(void *ptr, const char *file, int line);
void print_memory_report(void);

#define MALLOC(size) track_malloc((size), __FILE__, __LINE__)
#define FREE(ptr)    track_free((ptr), __FILE__, __LINE__)

#endif
