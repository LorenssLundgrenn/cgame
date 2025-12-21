#ifndef GAME_OBJECT_TYPE
#define GAME_OBJECT_TYPE

#include <stdbool.h>

#include "vec2d.h"

// Body: physical representation

typedef struct {
    Vec2d pos;
    char glyph;
    bool solid;
} Body;

// Actor: logical representation;

// implementation is specific to
// the type of object

typedef struct Object Object;
typedef struct Actor Actor;

typedef void (*ActorUpdateFn)(
    Actor* self, 
    Object* owner
);

typedef void (*ActorInteractFn)(
    Actor* self, 
    Object* owner, 
    Object* src
);

typedef void (*ActorDestroyFn)(
    Actor* self
);

struct Actor {
    ActorUpdateFn on_update;
    ActorInteractFn on_interact;
    ActorDestroyFn destroy;
};

// main game object struct
struct Object {
    Body body;
    Actor* actor;
};

// create a useable game object
Object* object_create(
    Vec2d pos, 
    char glyph, 
    bool solid
);

void actor_init(Actor* actor_wrapper);

// actor_wrapper->ActorDestroyFn MUST 
// be defined
void object_attatch_actor(
    Object* obj,
    Actor* actor_wrapper,
    size_t wrapper_size
);

void object_free(Object** obj);

void empty_ActorDestroyFn(Actor* actor);

// debug definitions

typedef struct PlayerActor {
    Actor base;
    double health;
} PlayerActor;

Object* player_create();

void player_update(
    Actor* player_actor,
    Object* player
);

void player_on_interact(
    Actor* self, 
    Object* owner, 
    Object* src
);

#endif