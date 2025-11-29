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
        Object* obj = parr_at(qtree->objects, i);

        if (qtree_insert(qtree->nw, obj)) continue;
        if (qtree_insert(qtree->ne, obj)) continue;
        if (qtree_insert(qtree->sw, obj)) continue;
        qtree_insert(qtree->se, obj);
    }

    parr_free(&qtree->objects);
}

int qtree_get_subdiv_width(Rect region) {
    return rect_get_width(region) / 2;
}

int qtree_get_subdiv_height(Rect region) {
    return rect_get_height(region) / 2;
}

bool qtree_can_subdiv(QTree* qtree) {
    int new_w = qtree_get_subdiv_width(qtree->region);
    int new_h = qtree_get_subdiv_height(qtree->region);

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

    int w = qtree_get_subdiv_width(qtree->region);
    int h = qtree_get_subdiv_height(qtree->region);

    Rect nw = { {x1, y1},       {x1+w-1, y1+h-1} };
    Rect ne = { {x1+w, y1},     {x2,     y1+h-1} };
    Rect sw = { {x1, y1+h},     {x1+w-1, y2} };
    Rect se = { {x1+w, y1+h},   {x2,     y2} };

    qtree->nw = make_qtree(nw);
    qtree->ne = make_qtree(ne);
    qtree->sw = make_qtree(sw);
    qtree->se = make_qtree(se);

    qtree_move_objects(qtree);

    qtree->is_leaf = false;
}

// external functions

QTree* make_qtree(Rect region) {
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

bool qtree_insert(QTree* qtree, Object* obj) {
    if (!rect_contains_vec2d(qtree->region, obj->pos)) {
        return false;
    }

    // object count must be lower than max capacity
    // if it's possible to subdivide. The node must
    // always be a leaf node to insert objects.
    if (( qtree->objects.size < QTREE_MAX_CAPACITY
        || !qtree_can_subdiv(qtree) )
        && qtree->is_leaf
    ) {
        parr_append(&qtree->objects, obj);
        return true;
    }

    if (qtree->is_leaf) {
        qtree_subdiv(qtree);
    }

    if (qtree_insert(qtree->nw, obj)) return true;
    if (qtree_insert(qtree->ne, obj)) return true;
    if (qtree_insert(qtree->sw, obj)) return true;
    if (qtree_insert(qtree->se, obj)) return true;

    return false;
}

void qtree_query(
    QTree* qtree, 
    Rect rect, 
    PArray* objects
) {
    if (!rect_intersects_rect(qtree->region, rect)) return;

    if (qtree->is_leaf) {
        for (int i = 0; i < qtree->objects.size; i++) {
            Object* obj = parr_at(qtree->objects, i);

            if (rect_contains_vec2d(rect, obj->pos)) {
                parr_append(objects, obj);
            }
        }
    } else {
        qtree_query(qtree->nw, rect, objects);
        qtree_query(qtree->ne, rect, objects);
        qtree_query(qtree->sw, rect, objects);
        qtree_query(qtree->se, rect, objects);
    }
}

void qtree_free(QTree* qtree) {
    if (qtree->objects.size > 0) {
        free_objects(&qtree->objects);
    }
    parr_free(&qtree->objects);

    if (!qtree->is_leaf) {
        qtree_free(qtree->nw);
        qtree_free(qtree->ne);
        qtree_free(qtree->sw);
        qtree_free(qtree->se);
    }

    free(qtree);
}