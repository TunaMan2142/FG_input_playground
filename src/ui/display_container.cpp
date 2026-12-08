#include "ui/display_container.hpp"
#include "raylib.h"
#include <cmath>
#include <algorithm>
    Vector2 DisplayContainer::get_center() const {
        return {bounds.x + (bounds.width / 2.0F), bounds.y + (bounds.height / 2.0F) };
    }
    // move logic
    void DisplayContainer::start_dragging(Vector2 mouse_position){
        is_dragging = true;
        move_offset = {mouse_position.x - bounds.x, mouse_position.y - bounds.y};
    }
    void DisplayContainer::update_move(Vector2 mouse_position){
        if (is_dragging){
            bounds.x = mouse_position.x - move_offset.x;
            bounds.y = mouse_position.y - move_offset.y;
        }
    }
    void DisplayContainer::stop_move(){
        is_dragging = false;
    }
    // resizing logic
    void resize_container_xy(Vector2 mouse_position);
    void resize_container_sq(Vector2 mouse_position);