#pragma once
#include "raylib.h"

struct DisplayContainer {
    Rectangle bounds;
    bool visible;
    // manipulation options
    bool is_dragging = false;
    Vector2 move_offset = {0, 0};
    DisplayContainer(Vector2 center, float width, float height, bool vis){
        bounds.width = width;
        bounds.height = height;
        bounds.x = center.x - (width / 2.0F);
        bounds.y = center.y - (height / 2.0F);
        visible = vis;
    }
    Vector2 get_center() const; 
    // move logic
    void start_dragging(Vector2 mouse_position);
    void update_move(Vector2 mouse_position);
    void stop_move();
    // resizing logic
    void resize_container_xy(Vector2 mouse_position);
    void resize_container_sq(Vector2 mouse_position);
};