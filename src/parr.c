#include <stdlib.h>
#include <stddef.h>

#include "parr.h"

void parr_init(PArray* li) {
    li->data = NULL;
    li->size = 0;
    li->capacity = 0;
}

void parr_ensure_capacity(PArray* li, size_t req_capacity) {
    if (li->capacity >= req_capacity) return;

    size_t new_capacity = li->capacity == 0 ? 4 : li->capacity * 2;
    if (new_capacity < req_capacity)
        new_capacity = req_capacity;

    void **new_data = realloc(li->data, new_capacity * sizeof(void*));
    if (!new_data) {
        perror("realloc failed");
        exit(1);
    }

    li->data = new_data;
    li->capacity = new_capacity;
}

void parr_append(PArray* li, void *data) {
    parr_ensure_capacity(li, li->size + 1);
    li->data[li->size++] = data;
}

void* parr_at(PArray li, size_t index) {
    if (index >= li.size) {
        perror("Index out of range");
        exit(1);
    }
    return li.data[index];
}

void parr_remove(PArray* li, size_t index) {
    if (index >= li->size) return;
    li->data[index] = li->data[li->size - 1];
    li->size--;
}

void parr_free(PArray* li) {
    free(li->data);
    li->data = NULL;
    li->size = 0;
    li->capacity = 0;
}