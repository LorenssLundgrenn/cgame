#include <stdbool.h>

#include "rect.h"
#include "vec2d.h"

// internal helper functions

bool rect_contains_x(Rect r, int x) {
    return x >= r.tl.x && x <= r.br.x;
}

bool rect_contains_y(Rect r, int y) {
    return y >= r.tl.y && y <= r.br.y;
}

// external functions

int rect_get_width(Rect r) {
    return r.br.x - r.tl.x + 1;
}

int rect_get_height(Rect r) {
    return r.br.y - r.tl.y + 1;
}

bool rect_contains_vec2d(Rect r, Vec2d v) {
    return (
        rect_contains_x(r, v.x)
        && rect_contains_y(r, v.y)
    );
}

bool rect_contains_rect(Rect c, Rect r) {
    return (
        rect_contains_vec2d(c, r.tl)
        && rect_contains_vec2d(c, r.br)
    );
}

bool rect_intersects_rect(Rect r1, Rect r2) {
    return !(
        r1.br.x < r2.tl.x ||  // r1 is left of r2
        r1.tl.x > r2.br.x ||  // r1 is right of r2
        r1.br.y < r2.tl.y ||  // r1 is above r2
        r1.tl.y > r2.br.y     // r1 is below r2
    );
}

void contain_vec2d(Rect c, Vec2d* v, bool wrap) {
    if (!rect_contains_x(c, v->x)) {
        if ((v->x > c.br.x) ^ wrap) v->x = c.br.x;
        else v->x = c.tl.x;
    }

    if (!rect_contains_y(c, v->y)) {
        if ((v->y > c.br.y) ^ wrap) v->y = c.br.y;
        else v->y = c.tl.y;
    }
}