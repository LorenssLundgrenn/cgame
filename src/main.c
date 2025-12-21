#include <stdlib.h>
#include <stdbool.h>

#include <ncurses.h>

#include "parr.h"
#include "vec2d.h"
#include "object.h"
#include "camera.h"
#include "rect.h"
#include "qtree.h"

#define KEY_ESCAPE 27

void cleanup() {
    endwin();
}

void init_ncurses() {
    initscr();

    start_color();
    if (!has_colors()) {
        cleanup();

        printf("Terminal does not support colors :c");
        exit(1);
    }

    cbreak();
    noecho();

    keypad(stdscr, TRUE);
}

bool check_collision(Vec2d pos, PArray objects) {
    for (int i = 0; i < objects.size; i++) {
        Object* obj = *(Object**)parr_at(objects, i);
        if (!obj->body.solid) continue;

        if (vec2d_equal(pos, obj->body.pos)) {
            return true;
        } 
    }

    return false;
}

void update_objects(PArray objects) {
    for (int i = 0; i < objects.size; i++) {
        Object* obj = *(Object**)parr_at(objects, i);
        if (obj->actor && obj->actor->on_update) {
            obj->actor->on_update(obj->actor, obj);
        }
    }
}

void draw_objects(
    PArray objects, 
    Camera cam
) {
    for (int i = 0; i < objects.size; i++) {
        Object* obj = *(Object**)parr_at(objects, i);

        Vec2d scr_pos = to_scr_pos(cam, obj->body.pos);
        if (rect_contains_vec2d(cam.viewport, obj->body.pos)) {
            mvaddch(scr_pos.y, scr_pos.x*2, obj->body.glyph);
        }
    }
}

void place_object(Object* obj, Vec2d pos, PArray objects) {
    if (obj->body.solid && !check_collision(pos, objects)) {
        obj->body.pos = pos;
    }
}

void move_object(Object* obj, int x, int y, PArray objects) {
    Vec2d obj_pos = obj->body.pos;
    Vec2d pos = {.x=obj_pos.x + x, .y=obj_pos.y + y};
    place_object(obj, pos, objects);
}

void free_objects(PArray objects) {
    for (int i = 0; i < objects.size; i++) {
        Object** obj = (Object**)parr_at(objects, i);
        object_free(obj);
    }
}

void main_loop() {
    Object* player = player_create();
    Camera cam = make_camera((Vec2d){0, 0}, 16, 16);
    Rect region = {.tl={0, 0}, .br={16, 16}};
    PArray objects; parr_init(&objects);

    parr_append(&objects, player);
    parr_append(&objects, debug_object_create((Vec2d){.x=1, .y=1}, '#', true));
    parr_append(&objects, debug_object_create((Vec2d){.x=10, .y=3}, '#', true));
    parr_append(&objects, debug_object_create((Vec2d){.x=6, .y=9}, '#', true));
    parr_append(&objects, debug_object_create((Vec2d){.x=5, .y=9}, '#', false));
    parr_append(&objects, debug_object_create((Vec2d){.x=4, .y=9}, '#', true));
    parr_append(&objects, debug_object_create((Vec2d){.x=0, .y=0}, 'i', false));
    parr_append(&objects, debug_object_create((Vec2d){.x=16, .y=16}, 'i', false));

    bool running = true;
    while (running) {
        contain_vec2d(region, &player->body.pos, false);
        camera_set_pos(&cam, player->body.pos);

        QTree* qtree = qtree_create(region);
        for (int i = 0; i < objects.size; i++) {
            qtree_insert(qtree, *parr_at(objects, i));
        }

        PArray nearby_objects; parr_init(&nearby_objects);
        qtree_query(qtree, cam.viewport, &nearby_objects);

        clear();

        update_objects(nearby_objects);

        // DEBUG:
        draw_objects(nearby_objects, cam);
        mvprintw(17, 0, 
            "player pos   | x: %d; y: %d", 
            player->body.pos.x, player->body.pos.y
        );
        mvprintw(18, 0, 
            "drawable obj | %d", nearby_objects.size
        );
        mvprintw(19, 0, 
            "player within viewport: %d", 
            rect_contains_vec2d(cam.viewport, player->body.pos)
        );

        refresh();

        int ch = getch();
        switch (ch) {
            case (KEY_ESCAPE):
                running = false;
                break;
            
            // DEBUG: trigger player on-interact function
            case ('k'):
                player->actor->on_interact(
                    player->actor, player, NULL
                );

                refresh();
                getch();

                break;

            // player controls
            case (KEY_UP):
                move_object(player, 0, -1, nearby_objects);
                break;
            case (KEY_DOWN):
                move_object(player, 0, 1, nearby_objects);
                break;
            case (KEY_RIGHT):
                move_object(player, 1, 0, nearby_objects);
                break;
            case (KEY_LEFT):
                move_object(player, -1, 0, nearby_objects);
                break;
            default: break;
        }

        parr_destroy(&nearby_objects);
        qtree_free(&qtree);
    }

    free_objects(objects);
    parr_destroy(&objects);

    player = NULL;
}

int main() {
    init_ncurses();
    main_loop();
    cleanup();

    return 0;
}