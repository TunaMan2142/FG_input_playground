#include "ui/display_container.hpp"
#include "raylib.h"
#include <cmath>
#include <algorithm>

void DisplayContainer::resize_container_xy(Vector2 mouse_position){
    width = (mouse_position.x - origin.x);
    height = (mouse_position.y - origin.y);
}
void DisplayContainer::resize_container_sq(Vector2 mouse_position){
    float scale_vector_len = sqrt(pow(mouse_position.x - origin.x, 2) + pow(mouse_position.y - origin.y, 2));
    width = (scale_vector_len / sqrt(2)) - origin.x;
    height = (scale_vector_len / sqrt(2)) - origin.y;
}
void DisplayContainer::move_container(Vector2 mouse_position){
    origin.x = mouse_position.x - center.x;
    origin.y = mouse_position.y - center.y;
}