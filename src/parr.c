#include <stdlib.h>
#include <stddef.h>

#include "parr.h"

void parr_init(PArray* parr_ptr) {
    parr_ptr->data = NULL;
    parr_ptr->size = 0;
    parr_ptr->capacity = 0;
}

void parr_destroy(PArray* parr_ptr) {
    if (parr_ptr->data) {
        free(parr_ptr->data);
    }

    parr_init(parr_ptr);
}

void parr_ensure_capacity(PArray* parr_ptr, size_t req_capacity) {
    if (parr_ptr->capacity >= req_capacity) return;

    size_t new_capacity = parr_ptr->capacity == 0 
                        ? 4 : parr_ptr->capacity * 2;
    if (new_capacity < req_capacity)
        new_capacity = req_capacity;

    void **new_data = realloc(
        parr_ptr->data, new_capacity * sizeof(void*)
    );
    if (!new_data) {
        perror("realloc failed");
        exit(1);
    }

    parr_ptr->data = new_data;
    parr_ptr->capacity = new_capacity;
}

void parr_append(PArray* parr_ptr, void *data) {
    parr_ensure_capacity(parr_ptr, parr_ptr->size + 1);
    parr_ptr->data[parr_ptr->size++] = data;
}

void** parr_at(PArray parr, size_t index) {
    if (index >= parr.size) {
        perror("Index out of range");
        exit(1);
    }
    return &parr.data[index];
}

void parr_remove(PArray* parr_ptr, size_t index) {
    if (index >= parr_ptr->size) return;
    parr_ptr->data[index] = parr_ptr->data[parr_ptr->size - 1];
    parr_ptr->size--;
}