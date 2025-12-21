#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "object.h"
#include "vec2d.h"

// internal helper functions

void assert_ActorDestroyFn(Actor* actor) {
    if (!actor->destroy) {
        fprintf(stderr, 
            "error: actor has no destroy function\n"
        );
        abort();
    }
}

// external functions

Object* object_create(
    Vec2d pos, 
    char glyph,
    bool solid
) {
    Object* obj = malloc(sizeof(Object));
    if (!obj) {
        fprintf(stderr, "failed to allocate object\n");
        abort();
    }

    Body* body = &obj->body;
    body->pos = pos;
    body->glyph = glyph;
    body->solid = solid;

    obj->actor = NULL;
    
    return obj;
}

void actor_init(Actor* actor_wrapper) {
    actor_wrapper->destroy = NULL;
    actor_wrapper->on_interact = NULL;
    actor_wrapper->on_update = NULL;
}

void object_attatch_actor(
    Object* obj, 
    Actor* actor_wrapper,
    size_t wrapper_size
) {
    assert_ActorDestroyFn(actor_wrapper);

    Actor* copy = malloc(wrapper_size);
    if (!copy) {
        fprintf(stderr, "failed to allocate actor\n");
        abort();
    }

    memcpy(copy, actor_wrapper, wrapper_size);
    obj->actor = copy;
}

void object_free(Object** obj_ptr) {
    if (!obj_ptr || !*obj_ptr) return;

    Object* obj = *obj_ptr;
    Actor* obj_actor = obj->actor;

    if (obj_actor != NULL) {
        assert_ActorDestroyFn(obj_actor);

        obj_actor->destroy(
            obj_actor
        );

        free(obj_actor);
        obj->actor = NULL;
    }

    free(obj);
    *obj_ptr = NULL;
}

void empty_ActorDestroyFn(Actor* actor) {

}

// debug implementation

#include <ncurses.h>

Object* player_create() {
    Object* player = object_create(
        (Vec2d){.x=5, .y=5}, 'P', true
    );

    PlayerActor player_actor;
    actor_init(&player_actor.base);
    
    player_actor.base.destroy = empty_ActorDestroyFn;
    player_actor.base.on_interact = player_on_interact;
    player_actor.base.on_update = player_update;
    player_actor.health = 100.0;

    object_attatch_actor(player, 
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