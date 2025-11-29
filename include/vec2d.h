#ifndef VECTOR_2D_TYPE
#define VECTOR_2D_TYPE

#include <stdbool.h>

typedef struct {
    int x;
    int y;
} Vec2d;

bool vec2d_equal(Vec2d v1, Vec2d v2);

#endif