#pragma once
#include "input/input_state.hpp"
#include "raylib.h"
#include <array>
#include <deque>

struct InputHistory {
    std::deque<InputRecord> records;
    // extended rolling buffer , only render the visible amount of records inferred from size
    int max_records = 50;
    Vector2 origin_point = {0.0F, 0.0F};
    float margin = 5.0F;
    float row_width = 340.0F;
    float base_row_height = 80.0F;
    float base_width = row_width + 10.0F;
    float base_height = (base_row_height * 12.0F) + 10.0F;

    // dynamic stuff
    std::array<Texture2D, 9> direction_textures;
    std::array<Texture2D, 4> action_textures;

    // this is experimental it will look better later on
    void load_textures();
    void unload_textures();

    // if current_state != records.front().state;
    void update(const InputState& current_state);
    void draw(Rectangle bounds);
};
