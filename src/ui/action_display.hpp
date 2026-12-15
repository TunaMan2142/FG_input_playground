#pragma once
#include "constants.hpp"
#include "input/input_state.hpp"
#include "raylib.h"
#include <array>
#include <bitset>

struct ActionDisplay {
    std::bitset<4> active_buttons = {};
    std::array<Texture2D, 4> button_textures = {};
	Vector2 origin_point = {0.0F, 0.0F};
    float base_height = 400.0F;
    float base_width = 600.0F;
    void draw(Rectangle bounds);
	// have to update every frame anyways
    void update(const InputState& current_state);
    void load_textures();
    void unload_textures();
};
