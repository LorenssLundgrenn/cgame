#ifndef GAME_OBJECT_TYPE
#define GAME_OBJECT_TYPE

#include <stdbool.h>

#include "vec2d.h"

typedef struct Object Object;
typedef struct Actor Actor;

// Body: physical representation

typedef struct {
    Vec2d pos;
    char glyph;
    bool solid;
} Body;

// Actor: logical representation

// implementation is specific to
// the type of object

typedef void (*ActorUpdateFn)(
    Actor* self, 
    Object* owner
);

typedef void (*ActorInteractFn)(
    Actor* self, 
    Object* owner, 
    Object* src
);

struct Actor {
    ActorUpdateFn on_update;
    ActorInteractFn on_interact;
};

// handles the destruction of game
// object component internals.
// should NOT free Object itself
typedef void (*ObjectDestroyFn)(
    Object* self
);

// main game object struct
// Object->destroy MUST be
// defined
struct Object {
    Body body;
    Actor* actor;
    ObjectDestroyFn destroy;
};

// suppress assertion error if there is no
// dynamically allocated memory to free
// within components
void empty_ObjectDestroyFn(Object* obj);

// create a useable game object with
// NULL initialized components
Object* object_create(
    Vec2d pos, 
    char glyph, 
    bool solid
);

// destroy and free components, free object and 
// set its pointer to NULL
void object_free(Object** obj);

// set functions to NULL in case unused
void actor_init(Actor* actor_wrapper);

// - takes ownership of a heap-allocated copy
// - caller retains ownership of actor wrapper
// - object_free() will free obj->actor
void object_attach_actor(
    Object* obj,
    Actor* actor_wrapper,
    size_t wrapper_size
);

// debug definitions

Object* debug_object_create(
    Vec2d pos, 
    char glyph, 
    bool solid
);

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

void player_destroy(Object* player);

#endif