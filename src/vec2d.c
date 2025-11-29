#include <stdbool.h>

#include "vec2d.h"

bool vec2d_equal(Vec2d v1, Vec2d v2) {
    return (v1.x == v2.x && v1.y == v2.y);
}