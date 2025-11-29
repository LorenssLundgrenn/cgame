#include <stdlib.h>
#include <stdbool.h>

#include <ncurses.h>

#include "object.h"
#include "vec2d.h"
#include "parr.h"

Object* make_object(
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

void free_objects(PArray* objects) {
    for (size_t i = 0; i < objects->size; i++) {
        free(objects->data[i]);
    }
    objects->size = 0;
}