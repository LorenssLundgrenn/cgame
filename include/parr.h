#ifndef DYNAMIC_POINTER_ARRAY
#define DYNAMIC_POINTER_ARRAY

#include <stddef.h>

typedef struct {
    void** data; // pointer array
    size_t size;
    size_t capacity;
} PArray;

void parr_init(PArray* li);
void parr_append(PArray* li, void *data);
void* parr_at(PArray li, size_t index);
void parr_remove(PArray* li, size_t index);
void parr_free(PArray* li);

#endif