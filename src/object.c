#include <stdlib.h>
#include <stdbool.h>

#include <ncurses.h>

#include "object.h"
#include "vec2d.h"
#include "parr.h"

Object* object_create(
    Vec2d pos, 
    char ch,
    bool corp
) {
    Object* obj = malloc(sizeof(Object));
    obj->pos = pos;
    obj->ch = ch;
    obj->corp = corp;
    
    return obj;
}

void object_free(Object** obj) {
    if (obj && *obj) {
        free(*obj);
        *obj = NULL;
    }
}