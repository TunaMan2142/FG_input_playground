#include "ui/input_history.hpp"
#include "constants.hpp"
#include <iostream>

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
	for (int i = 0; i < 4; ++i){
		std::string filename = std::string(ASSETS_PATH) + "melty_" + button_names[i] + "_button.png";
		Image img = LoadImage(filename.c_str());
		if (IsImageValid(img)){
			action_textures[i] = LoadTextureFromImage(img);
			// need one more array for the inactive state textures since both will be drawn all the time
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
void InputHistory::draw() {
    Rectangle history_background = {origin_point.x, origin_point.y, row_width + 8.0F, max_records * row_height + 4.0F};
    //  void DrawRectangleRounded(Rectangle rec, float roundness, int segments,
    //  Color color);
    // DrawRectangleRounded(history_background, 0.5f, 36, Fade(DARKGRAY, 0.4f));
    for (int i = 0; i < records.size(); ++i) {
        if (records.empty()) {
            return;
        };
        Rectangle entry_bg = {
            origin_point.x + 4.0F,
            origin_point.y + 2.0F + row_height * i,
            row_width,
            row_height,
        };
        // the final part will most likely pull 13 textures and display them in
        // dir[1-9] + btn[A-D] format the draw text function will be reduced to
        // just display the frame counter the input was not changed in
        // iterate over every element of the records deque and draw a history record
        // on a slightly darkened background
        if (i % 2 == 0) {
            DrawRectangleRounded(entry_bg, 0.5F, 36, Fade(DARKGRAY, 0.2F));
        } else {
            DrawRectangleRounded(entry_bg, 0.5F, 36, Fade(DARKGRAY, 0.5F));
        }
        int dir_tex_index = records[i].state.active_direction - 1;
        // for drawing actions need to put all 4 buttons on display always and only modify the active ones each frame so
        // flow is like: initialize all 4, iterate over all action_textures check if state.bitset[i] == 1 ? render color
        // : render faded+dark then draw all 4 to the screen with D slightly offset downwards, this will take a bunch of
        // space so it's best we expand the scroller width draw direction
        DrawTextureEx(direction_textures[dir_tex_index],
                      {(origin_point.x + entry_bg.width) / 5, (origin_point.y + (row_height / 3) + (row_height * i))},
                      0.0F, 0.5F, WHITE);
        // draw action
        // DrawTextureEX()
        // DrawText(std::to_string(records[i].state.active_direction).c_str(),
        //         (origin_point.x + entry_bg.width) / 5,
        //         (origin_point.y + (row_height / 3) + (row_height * i)), 50,
        //         BLUE);
        // draw frame counter
        DrawText(std::to_string(records[i].frame_count).c_str(), (origin_point.x + (3 * (entry_bg.width / 5))),
                 (origin_point.y + (row_height / 3) + (row_height * i)), 50, BLACK);
    };
};
