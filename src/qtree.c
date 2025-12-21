#include <stdlib.h>
#include <stdbool.h>

#include "qtree.h"
#include "rect.h"
#include "parr.h"
#include "object.h"
#include "vec2d.h"

// internal helper functions

void qtree_move_objects(QTree* qtree) {
    for (int i = 0; i < qtree->objects.size; i++) {
        Object* obj = *parr_at(qtree->objects, i);

        if (qtree_insert(qtree->nw, obj)) continue;
        if (qtree_insert(qtree->ne, obj)) continue;
        if (qtree_insert(qtree->sw, obj)) continue;
        qtree_insert(qtree->se, obj);
    }

    parr_destroy(&qtree->objects);
}

int qtree_calc_subdiv_width(Rect region) {
    return rect_get_width(region) / 2;
}

int qtree_calc_subdiv_height(Rect region) {
    return rect_get_height(region) / 2;
}

bool qtree_can_subdiv(QTree* qtree) {
    int new_w = qtree_calc_subdiv_width(qtree->region);
    int new_h = qtree_calc_subdiv_height(qtree->region);

    if (
        new_w < QTREE_MIN_SUBDIV_SIZE    
        || new_h < QTREE_MIN_SUBDIV_SIZE
    ) { return false; } else { return true; }
}

void qtree_subdiv(QTree* qtree) {
    int x1 = qtree->region.tl.x;
    int y1 = qtree->region.tl.y;
    int x2 = qtree->region.br.x;
    int y2 = qtree->region.br.y;

    int w = qtree_calc_subdiv_width(qtree->region);
    int h = qtree_calc_subdiv_height(qtree->region);

    Rect nw_rect = { {x1, y1},       {x1+w-1, y1+h-1} };
    Rect ne_rect = { {x1+w, y1},     {x2,     y1+h-1} };
    Rect sw_rect = { {x1, y1+h},     {x1+w-1, y2} };
    Rect se_rect = { {x1+w, y1+h},   {x2,     y2} };

    qtree->nw = qtree_create(nw_rect);
    qtree->ne = qtree_create(ne_rect);
    qtree->sw = qtree_create(sw_rect);
    qtree->se = qtree_create(se_rect);

    qtree_move_objects(qtree);

    qtree->is_leaf = false;
}

// external functions

QTree* qtree_create(Rect region) {
    QTree* qtree = malloc(sizeof(QTree));

    parr_init(&qtree->objects);
    qtree->region = region;
    qtree->is_leaf = true;

    qtree->nw = NULL;
    qtree->ne = NULL;
    qtree->sw = NULL;
    qtree->se = NULL;

    return qtree;
}

void qtree_free(QTree** qtree_ptr) {
    if (!qtree_ptr || !*qtree_ptr) return;
    QTree* qtree = *qtree_ptr;

    if (!qtree->is_leaf) {
        qtree_free(&qtree->nw);
        qtree_free(&qtree->ne);
        qtree_free(&qtree->sw);
        qtree_free(&qtree->se);
        qtree->is_leaf = true;
    }

    parr_destroy(&qtree->objects);
    qtree->region = (Rect){
        .tl = {0, 0},
        .br = {0, 0}
    };

    free(*qtree_ptr);
    *qtree_ptr = NULL;
}

bool qtree_insert(QTree* qtree, Object* obj) {
    if (!rect_contains_vec2d(qtree->region, obj->body.pos)) {
        return false;
    }

    if (qtree->is_leaf) {
        if (
            qtree->objects.size < QTREE_MAX_CAPACITY
            || !qtree_can_subdiv(qtree)
        ) {
            parr_append(&qtree->objects, obj);
            return true;
        } 
        
        else {
            qtree_subdiv(qtree);
        }
    }

    if (qtree_insert(qtree->nw, obj)) return true;
    if (qtree_insert(qtree->ne, obj)) return true;
    if (qtree_insert(qtree->sw, obj)) return true;
    if (qtree_insert(qtree->se, obj)) return true;

    return false;
}

void qtree_query(
    QTree* qtree, 
    Rect search_area, 
    PArray* result_ptr
) {
    if (!rect_intersects_rect(qtree->region, search_area)) return;

    if (qtree->is_leaf) {
        for (int i = 0; i < qtree->objects.size; i++) {
            Object* obj = *parr_at(qtree->objects, i);

            if (rect_contains_vec2d(search_area, obj->body.pos)) {
                parr_append(result_ptr, obj);
            }
        }
    } else {
        qtree_query(qtree->nw, search_area, result_ptr);
        qtree_query(qtree->ne, search_area, result_ptr);
        qtree_query(qtree->sw, search_area, result_ptr);
        qtree_query(qtree->se, search_area, result_ptr);
    }
}