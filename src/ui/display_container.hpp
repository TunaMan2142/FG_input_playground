#pragma once
#include "raylib.h"

struct DisplayContainer {
    float width;
    float height;
    bool visible;
    Vector2 origin;
    Vector2 center;
    Rectangle bounds;
    DisplayContainer(Vector2 origin, float width, float height, bool visible){
        this->origin.x = origin.x;
        this->origin.y = origin.y;
        this->width = width;
        this->height = height;
        this->visible = visible;
        center = {origin.x - width/2, origin.y - height/2};
        bounds = {origin.x, origin.y, width, height};
    };
    void resize_container_xy(Vector2 mouse_position);
    void resize_container_sq(Vector2 mouse_position);
    void move_container(Vector2 mouse_position);
};