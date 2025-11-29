#ifndef GAME_OBJECT_TYPE
#define GAME_OBJECT_TYPE

#include <stdbool.h>

#include "vec2d.h"
#include "parr.h"

typedef struct {
    Vec2d pos;
    char ch;
    bool corp;
} Object;

Object* make_object(
    Vec2d pos, 
    char ch, 
    bool corp
);

void free_objects(PArray* objects);

#endif