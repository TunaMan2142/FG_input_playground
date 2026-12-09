#pragma once
#include "raylib.h"

class DisplayContainer {
    public:
        Rectangle bounds;
        bool visible;
        // manipulation options
        bool is_dragging = false;
        bool is_resizing = false;
        bool square = false;
        Vector2 move_offset = {0, 0};
        float scale_mark_size = 20.0F;

        DisplayContainer(Vector2 center, float width, float height, bool vis, bool square);
        // 
        Vector2 get_center() const; 
        //input state
        void handle_input(Vector2 mouse_pos);
        void update(Vector2 mouse_pos);
        // drawing handles 
        void draw_handles(Vector2 mouse_pos);
    private:
        Rectangle get_resize_handle() const;

        void resize_container_sq(Vector2 mouse_pos);
        void resize_container_xy(Vector2 mouse_pos);

};