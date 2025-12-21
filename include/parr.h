#ifndef DYNAMIC_POINTER_ARRAY
#define DYNAMIC_POINTER_ARRAY

#include <stddef.h>

typedef struct {
    void** data; // pointer array
    size_t size;
    size_t capacity;
} PArray;

void parr_init(PArray* parr_ptr);
void parr_destroy(PArray* parr_ptr);

void parr_append(PArray* parr_ptr, void *data);
void** parr_at(PArray parr, size_t index);
void parr_remove(PArray* parr_ptr, size_t index);

#endif