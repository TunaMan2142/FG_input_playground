#include "ui/input_history.hpp"
#include "constants.hpp"
#include "input/input_state.hpp"
#include "raylib.h"
#include "rlgl.h"
#include <iostream>
#include <string>

void InputHistory::load_textures() {
    for (int i = 0; i < 9; ++i) { // load direction indicator textures
        std::string filename = std::string(ASSETS_PATH) + "dir_" + std::to_string(i + 1) + "_white.png";
        Image img = LoadImage(filename.c_str());
        if (IsImageValid(img)) {
            direction_textures[i] = LoadTextureFromImage(img);
            UnloadImage(img);
        } else {
            std::cerr << "failed to load texture: " << filename << '\n';
            direction_textures[i] = LoadTextureFromImage(GenImageColor(32, 32, BLANK));
        }
    }
    for (int i = 0; i < 4; ++i) {
        std::string filename = std::string(ASSETS_PATH) + "melty_" + button_names[i] + "_button.png";
        Image img = LoadImage(filename.c_str());
        if (IsImageValid(img)) {
            action_textures[i] = LoadTextureFromImage(img);
            UnloadImage(img);
        } else {
            std::cerr << "failed to load texture: " << filename << '\n';
            action_textures[i] = LoadTextureFromImage(GenImageColor(32, 32, BLANK));
        }
    }
};
void InputHistory::unload_textures() {
    for (auto& tex : direction_textures) {
        UnloadTexture(tex);
    }
    for (auto& tex : action_textures) {
        UnloadTexture(tex);
    }
}
void InputHistory::update(const InputState& current_state) {
    if (records.empty()) {
        records.push_front(InputRecord{current_state, 1});
        return;
    };
    if (current_state != records.front().state) {
        records.push_front(InputRecord{current_state, 1});
        if (records.size() > max_records) {
            records.pop_back();
        };
    } else {
        if (records.front().frame_count == 999) {
        } else {
            records.front().frame_count++;
        };
    };
};
void InputHistory::draw(Rectangle bounds) {
    if (records.empty()) {
        return;
    };
    // scaling factors
    float scale_x = bounds.width / base_width;
    float scale_y = scale_x;
    // how many rows of info can fit in window
    float scaled_row_height = base_row_height * scale_y;
    int visible_capacity = static_cast<int>(bounds.height / scaled_row_height);
    // clamp capacity
    visible_capacity = std::max(1, std::min(visible_capacity, max_records));
    int draw_count = std::min(visible_capacity, static_cast<int>(records.size()));
    
    // push matrix to stack
    rlPushMatrix();
    // linear transformation from (0, 0) -> (actual.x, actual.y)
    rlTranslatef(bounds.x, bounds.y, 0.0F);
    // vector scale the element
    rlScalef(scale_x, scale_y, 1.0F);

    // draw every row that fits in the window
    for (int i = 0; i < draw_count; ++i) {
        InputRecord record = records[i];
        float record_y = (base_row_height * i) + margin;
        // define the record's bg parameters
        Rectangle row_bg = {
            margin,
            record_y,
            row_width,
            base_row_height,
        };
        // draw background with swapping color every other record
        Color bg_color = (i % 2 == 0) ? Fade(DARKGRAY, 0.2F) : Fade(DARKGRAY, 0.5F);
        DrawRectangleRounded(row_bg, 0.5F, 36, bg_color);

        int dir_tex_index = record.state.active_direction - 1;
        DrawTextureEx(direction_textures[dir_tex_index],
                      {(margin + 60.0F), record_y + (base_row_height / 3.0F)},
                      0.0F, 0.5F, WHITE);
        // draw action
        float base_x = margin + 100.0F; // adjusted for the size of the direction texture
        float base_y = (record_y + (base_row_height / 5.0F));
        float button_size = 28.0F;
        float padding = 5.0F;

        for (int t = 0; t < 4; ++t) {
            bool is_active = records[i].state.action_buttons[t];
            Color tint = is_active ? WHITE : inactive_tint;
            float draw_x = base_x + (button_x_offsets[t] * (button_size + padding));
            float draw_y = base_y + (button_y_offsets[t] * (button_size + padding));
            //{(origin_point.x + entry_bg.width) / 5, (origin_point.y + (target_row_height / 3) + (target_row_height * i))}
            DrawTextureEx(action_textures[t], {draw_x, draw_y}, 0.0F, 0.10F, tint);
        }

        // DrawText(std::to_string(records[i].state.active_direction).c_str(),
        //         (origin_point.x + entry_bg.width) / 5,
        //         (origin_point.y + (target_row_height / 3) + (target_row_height * i)), 50,
        //         BLUE);
        // draw frame counter I need to change the font to something more readable
        DrawText(std::to_string(records[i].frame_count).c_str(),
                 (margin + 115.0F + (4 * (button_size + padding))),
                 (record_y + (base_row_height / 3.0F)), 50, BLACK);
    };
    rlPopMatrix();
};
