#ifndef MEMORY_TRACKER_H
#define MEMORY_TRACKER_H

#include <stdlib.h>

void *tracked_malloc(size_t size, const char *file, int line);
void tracked_free(void *ptr, const char *file, int line);
int memory_tracker_active_count(void);

#define MALLOC(size) tracked_malloc((size), __FILE__, __LINE__)
#define FREE(ptr) tracked_free((ptr), __FILE__, __LINE__)

#endif
