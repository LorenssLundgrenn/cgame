#ifndef RECTANGLE_TYPE
#define RECTANGLE_TYPE

#include <stdbool.h>

#include "vec2d.h"

typedef struct {
    Vec2d tl; // top-left vertex
    Vec2d br; // bottom-right vertex
} Rect;

int rect_get_width(Rect r);
int rect_get_height(Rect r);

bool rect_contains_vec2d(Rect r, Vec2d v);
bool rect_contains_rect(Rect c, Rect r);
bool rect_intersects_rect(Rect r1, Rect r2);
void contain_vec2d(Rect c, Vec2d* v, bool wrap);

#endif