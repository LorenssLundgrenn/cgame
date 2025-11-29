#include "camera.h"
#include "vec2d.h"
#include "rect.h"

Camera make_camera(Vec2d pos, int w, int h) {
    if (w < 0) w = 0;
    else if (w % 2 == 0) w++;

    if (h < 0) h = 0;
    if (h % 2 == 0) h++;

    Camera cam = {.w=w, .h=h};
    camera_set_pos(&cam, pos);

    return cam;
}

int camera_get_radial_w(Camera cam) {
    return (cam.w-1) / 2;
}

int camera_get_radial_h(Camera cam) {
    return (cam.h-1) / 2;
}

void camera_set_pos(Camera* cam, Vec2d new_pos) {
    cam->pos = new_pos;

    int rw = camera_get_radial_w(*cam);
    int rh = camera_get_radial_h(*cam);
    cam->viewport = (Rect){
        .tl={
            .x=new_pos.x - rw,
            .y=new_pos.y - rh
        },
        .br={
            .x=new_pos.x + rw,
            .y=new_pos.y + rh
        }
    };
}

Vec2d to_scr_pos(Camera cam, Vec2d pos) {
    return (Vec2d) {
        .x = pos.x - cam.pos.x + camera_get_radial_w(cam),
        .y = pos.y - cam.pos.y + camera_get_radial_h(cam)
    };
}
