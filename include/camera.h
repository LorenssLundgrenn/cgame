#ifndef CAMERA_TYPE
#define CAMERA_TYPE

#include "vec2d.h"
#include "rect.h"

typedef struct {
    Vec2d pos;
    int w, h;
    Rect viewport;
} Camera;

Camera make_camera(Vec2d pos, int w, int h);
int camera_get_radial_w(Camera cam);
int camera_get_radial_h(Camera cam);
void camera_set_pos(Camera* cam, Vec2d new_pos);
Vec2d to_scr_pos(Camera cam, Vec2d pos);

#endif