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

void draw_objects(
    PArray objects, 
    Camera cam
) {
    for (int i = 0; i < objects.size; i++) {
        Object obj = *(Object*)parr_at(objects, i);

        Vec2d scr_pos = to_scr_pos(cam, obj.pos);
        if (rect_contains_vec2d(cam.viewport, obj.pos)) {
            mvaddch(scr_pos.y, scr_pos.x*2, obj.ch);
        }
    }
}

void update_objects(PArray objects) {
    /*for (int i = 0; i < n_objects; i++) {
        object obj = objects[i];
    }*/
}

bool check_collision(Vec2d pos, PArray objects) {
    for (int i = 0; i < objects.size; i++) {
        Object obj = *(Object*)parr_at(objects, i);
        if (!obj.corp) continue;

        if (vec2d_equal(pos, obj.pos)) {
            return true;
        } 
    }

    return false;
}

void place_object(Object* obj, Vec2d pos, PArray objects) {
    if (obj->corp && !check_collision(pos, objects)) {
        obj->pos = pos;
    }
}

void move_object(Object* obj, int x, int y, PArray objects) {
    Vec2d pos = {.x=obj->pos.x + x, .y=obj->pos.y + y};
    place_object(obj, pos, objects);
}

void main_loop() {
    Object* player = make_object((Vec2d){.x=5, .y=5}, 'P', true);
    Camera cam = make_camera((Vec2d){0, 0}, 16, 16);
    Rect region = {.tl={0, 0}, .br={16, 16}};
    QTree* qtree = make_qtree(region);

    qtree_insert(qtree, player);
    qtree_insert(qtree, make_object((Vec2d){.x=1, .y=1}, '#', true));
    qtree_insert(qtree, make_object((Vec2d){.x=10, .y=3}, '#', true));
    qtree_insert(qtree, make_object((Vec2d){.x=6, .y=9}, '#', true));
    qtree_insert(qtree, make_object((Vec2d){.x=5, .y=9}, '#', false));
    qtree_insert(qtree, make_object((Vec2d){.x=4, .y=9}, '#', true));
    qtree_insert(qtree, make_object((Vec2d){.x=0, .y=0}, 'i', false));
    qtree_insert(qtree, make_object((Vec2d){.x=16, .y=16}, 'i', false));

    bool running = true;
    while (running) {
        contain_vec2d(region, &player->pos, true);
        camera_set_pos(&cam, player->pos);

        PArray objects;
        parr_init(&objects);
        qtree_query(qtree, cam.viewport, &objects);

        //update_objects(objects);

        clear();

        draw_objects(objects, cam);
        mvprintw(17, 0, "player pos   | x: %d; y: %d", player->pos.x, player->pos.y);
        mvprintw(18, 0, "drawable obj | %d", objects.size);
        mvprintw(19, 0, "player within viewport: %d", rect_contains_vec2d(cam.viewport, player->pos));

        refresh(); 

        int ch = getch();
        switch (ch) {
            case (KEY_ESCAPE):
                running = false;
                break;

            // player controls
            case ('k'):
                qtree_insert(qtree, make_object(
                    (Vec2d){.x=player->pos.x, .y=player->pos.y}, '.', false)
                );
                break;
            case (KEY_UP):
                move_object(player, 0, -1, objects);
                break;
            case (KEY_DOWN):
                move_object(player, 0, 1, objects);
                break;
            case (KEY_RIGHT):
                move_object(player, 1, 0, objects);
                break;
            case (KEY_LEFT):
                move_object(player, -1, 0, objects);
                break;
            default: break;
        }

        parr_free(&objects);
    }

    qtree_free(qtree);
}

int main() {
    init_ncurses();
    main_loop();
    cleanup();

    return 0;
}