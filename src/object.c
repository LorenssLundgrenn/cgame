#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "object.h"
#include "vec2d.h"

// internal helper functions

void assert_ObjectDestroyFn(Object* obj) {
    if (!obj->destroy) {
        fprintf(stderr, 
            "assertion error: object has "
            "no destroy function\n"
        );
        abort();
    }
}

// external functions

void empty_ObjectDestroyFn(Object* obj) { }

Object* object_create(
    Vec2d pos, 
    char glyph,
    bool solid
) {
    Object* obj = malloc(sizeof(Object));
    if (!obj) {
        fprintf(stderr, 
            "failed to allocate object\n"
        );
        abort();
    }

    obj->body = (Body){
        .pos = pos,
        .glyph = glyph,
        .solid = solid
    };

    obj->actor = NULL;
    obj->destroy = NULL;
    
    return obj;
}

void object_free(Object** obj_ptr) {
    if (!obj_ptr || !*obj_ptr) return;

    Object* obj = *obj_ptr;
    Actor* obj_actor = obj->actor;

    assert_ObjectDestroyFn(obj);
    obj->destroy(obj);

    free(obj_actor);
    obj->actor = NULL;

    free(obj);
    *obj_ptr = NULL;
}

void actor_init(Actor* actor_wrapper) {
    actor_wrapper->on_interact = NULL;
    actor_wrapper->on_update = NULL;
}

void object_attach_actor(
    Object* obj, 
    Actor* actor_wrapper,
    size_t wrapper_size
) {
    if (obj->actor) {
        fprintf(stderr, 
            "can't attach actor to object"
            "with a valid actor\n"
        );
        abort();
    }
    
    Actor* copy = malloc(wrapper_size);
    if (!copy) {
        fprintf(stderr, 
            "failed to allocate actor\n"
        );
        abort();
    }

    memcpy(copy, actor_wrapper, wrapper_size);
    obj->actor = copy;
}

// debug implementation

#include <ncurses.h>

Object* debug_object_create(
    Vec2d pos, 
    char glyph, 
    bool solid
) {
    Object* obj = object_create(pos, glyph, solid);
    obj->destroy = empty_ObjectDestroyFn;
    return obj;
}

Object* player_create() {
    Object* player = object_create(
        (Vec2d){.x=5, .y=5}, 'P', true
    );
    player->destroy = player_destroy;

    PlayerActor player_actor;
    actor_init(&player_actor.base);

    player_actor.base = (Actor){
        .on_interact = player_on_interact,
        .on_update = player_update
    };
    player_actor.health = 100.0;

    object_attach_actor(player,     
        (Actor*)&player_actor, 
        sizeof(PlayerActor)
    );

    return player;
}

void player_update(
    Actor* player_actor,
    Object* player
) {
    static int n = 0;
    n++;

    mvprintw(20, 0, 
        "player update called %d times", n
    );
}

void player_on_interact(
    Actor* self, 
    Object* owner, 
    Object* src
) {
    mvprintw(21, 0, 
        "player interact fn called, health: %f",
        ((PlayerActor*)self)->health
    );
}

void player_destroy(Object* player) {
    printf("called player destroy function\n");
}