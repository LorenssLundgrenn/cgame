#ifndef QUAD_TREE_TYPE
#define QUAD_TREE_TYPE

#define QTREE_MAX_CAPACITY 4
#define QTREE_MIN_SUBDIV_SIZE 8

#include <stdbool.h>

#include "object.h"
#include "rect.h"
#include "parr.h"

typedef struct QTree {
    PArray objects;
    Rect region;
    bool is_leaf;

    struct QTree* nw;
    struct QTree* ne;
    struct QTree* sw;
    struct QTree* se;
} QTree;

QTree* qtree_create(Rect region);
void qtree_free(QTree** qtree_ptr);

bool qtree_insert(QTree* qtree, Object* obj);
void qtree_query(
    QTree* qtree, 
    Rect search_area, 
    PArray* result_ptr
);

#endif