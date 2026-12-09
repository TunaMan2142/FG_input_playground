#include "ui/display_container.hpp"
#include "raylib.h"
#include <cmath>
#include <algorithm>
    DisplayContainer::DisplayContainer(Vector2 center, float width, float height, bool vis, bool sq){
        bounds.width = width;
        bounds.height = height;
        bounds.x = center.x - (width / 2.0F);
        bounds.y = center.y - (height / 2.0F);
        visible = vis;
        square = sq;
    }
    Vector2 DisplayContainer::get_center() const {
        return {bounds.x + (bounds.width / 2.0F), bounds.y + (bounds.height / 2.0F) };
    }
    // move logic
    Rectangle DisplayContainer::get_resize_handle() const{
        return {
            bounds.x + bounds.width - scale_mark_size,
            bounds.y + bounds.height - scale_mark_size,
            scale_mark_size,
            scale_mark_size,
        };
    }
    void DisplayContainer::handle_input(Vector2 mouse_pos){
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            if (CheckCollisionPointRec(mouse_pos, get_resize_handle())){
                is_resizing = true;
            }
            else if (CheckCollisionPointRec(mouse_pos, bounds)) {
                is_dragging = true;
                move_offset = {mouse_pos.x - bounds.x, mouse_pos.y - bounds.y};
            }
        }
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)){
            is_resizing = false;
            is_dragging = false;
        }
    }
    void DisplayContainer::update(Vector2 mouse_pos){
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
            if (is_resizing && square){
                resize_container_sq(mouse_pos);
            }
            else if (is_resizing){
                resize_container_xy(mouse_pos);
            }
            else if (is_dragging){
                bounds.x = mouse_pos.x - move_offset.x;
                bounds.y = mouse_pos.y - move_offset.y;
            }
        }
    }
    void DisplayContainer::resize_container_sq(Vector2 mouse_position){
        if (is_resizing){
            // resize function for square containers that have to keep x=y aspect ratio
            float dx = mouse_position.x - bounds.x;
            float dy = mouse_position.y - bounds.y;
            float new_size = std::max(dx, dy);
            if (new_size < scale_mark_size){
                new_size = scale_mark_size;
            }
            float max_x = GetScreenWidth() - bounds.x;
            float max_y = GetScreenHeight() - bounds.y;
            float max_size = std::min(max_x, max_y);
            if (new_size > max_size){
                new_size = max_size;
            }
            bounds.width = new_size;
            bounds.height = new_size;
        }
    }
    void DisplayContainer::resize_container_xy(Vector2 mouse_position){
        if (is_resizing){
            bounds.width = mouse_position.x - bounds.x;
            bounds.height = mouse_position.y - bounds.y;
            if(bounds.width < scale_mark_size){
                bounds.width = scale_mark_size;
            }
            if(bounds.height < scale_mark_size){
                bounds.height = scale_mark_size;
            }
            if(bounds.width > (GetScreenWidth() - bounds.x)){
                bounds.width = GetScreenWidth() - bounds.x;
            }
            if(bounds.height > (GetScreenHeight() - bounds.y)){
                bounds.height = GetScreenHeight() - bounds.y;
            }
        }

    }
    void DisplayContainer::draw_handles(Vector2 mouse_pos){
        bool is_hovered = CheckCollisionPointRec(mouse_pos, bounds);
        if (is_hovered || is_dragging || is_resizing){
            // draw border 
            DrawRectangleLinesEx(bounds, 1, RED);
            // draw resize triangle in the corner
            DrawTriangle((Vector2){bounds.x + bounds.width - scale_mark_size, bounds.y + bounds.height},
                        (Vector2){bounds.x + bounds.width, bounds.y + bounds.height},
                        (Vector2){bounds.x + bounds.width, bounds.y + bounds.height - scale_mark_size}, RED);
        }
    }