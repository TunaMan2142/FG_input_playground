#include "ui/action_display.hpp"
#include "constants.hpp"
#include "input/input_state.hpp"
#include "raylib.h"
#include "rlgl.h"
#include <iostream>
#include <string>

void ActionDisplay::load_textures() {
    for (int i = 0; i < 4; ++i) {
        std::string filename = std::string(ASSETS_PATH) + "melty_" + button_names[i] + "_button.png";
        Image img = LoadImage(filename.c_str());
        if (IsImageValid(img)) {
            button_textures[i] = LoadTextureFromImage(img);
            UnloadImage(img);
        } else {
            std::cerr << "failed to load texture: " << filename << '\n';
            button_textures[i] = LoadTextureFromImage(GenImageColor(32, 32, BLANK));
        }
    }
}
void ActionDisplay::unload_textures() {
    for (auto& tex : button_textures) {
        UnloadTexture(tex);
    }
}

void ActionDisplay::update(const InputState& current_state) {
    // this can't have an animation to prevent misreading charge timing
    if (current_state.action_buttons != active_buttons) {
        active_buttons = current_state.action_buttons;
    }
}
void ActionDisplay::draw(Rectangle bounds) {
    float scale_x = bounds.width / base_width;
    float scale_y = scale_x;
    // matrix magic
    rlPushMatrix();
    rlTranslatef(bounds.x, bounds.y, 0.0F);
    rlScalef(scale_x, scale_y, 1.0F);
    // draw the content of the container with origin at 0,0
    Rectangle bg = {
        origin_point.x,
        origin_point.y,
        base_width,
        base_height,

    };
    Color bg_color = Fade(DARKGRAY, 0.5F);
    DrawRectangleRounded(bg, 0.5F, 36, bg_color);
    float base_x = origin_point.x + 100.0F;
    float base_y = origin_point.y;
    float button_size = 50.0F;
    float padding = 5.0F;
    for (int i = 0; i < 4; ++i) {
        bool is_active = active_buttons[i];
        Color tint = is_active ? WHITE : inactive_tint;
        float draw_x = base_x + (button_x_offsets[i] * (button_size + padding));
        float draw_y = base_y + (button_y_offsets[i] * (button_size + padding));
        //{(origin_point.x + entry_bg.width) / 5, (origin_point.y + (target_row_height / 3) + (target_row_height * i))}
        DrawTextureEx(button_textures[i], {draw_x, draw_y}, 0.0F, 0.10F, tint);
    }
	rlPopMatrix();
}
