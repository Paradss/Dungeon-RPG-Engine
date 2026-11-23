#ifndef MEMORY_TRACKER_H
#define MEMORY_TRACKER_H

#include <stdlib.h>

void* tracked_malloc(size_t size, const char *file, int line);
void tracked_free(void *ptr, const char *file, int line);

#define MALLOC(size) tracked_malloc(size, __FILE__, __LINE__); 
#define FREE(ptr) tracked_free(ptr, __FILE__, __LINE__); 

#endif