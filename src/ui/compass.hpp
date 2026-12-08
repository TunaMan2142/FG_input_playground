#pragma once
#include "constants.hpp"
#include "input/input_state.hpp"
#include "raylib.h"
#include <array>
#include <bitset>
#include <cassert>
#include <vector>

struct DirectionChange {
    int source;
    int destination;
    Color trail_color;
    float life;
    float decay_rate;
    DirectionChange(int from, int to) {
        source = from;
        destination = to;
        trail_color = LIME;
        life = 2.0F;
        decay_rate = 8.0F;
    };
};
struct Node {
    int node_id = 0;
    float light_intensity = 0.0F;
};
struct ButtonIcon {
	int button_id;
    int node_id;
	float life;
	float decay_rate;
};
struct Compass {
    const float base_radius = 200.0F;
    std::array<Node, 9> nodes = {{
        {1, 0.0F}, {2, 0.0F}, {3, 0.0F},
        {4, 0.0F}, {5, 0.0F}, {6, 0.0F},
        {7, 0.0F}, {8, 0.0F}, {9, 0.0F},
    }};
    int current_direction = 5;
    int previous_direction = 5;
    const float cf = 0.85; // adjusts the curvature of the compass shape
    const Vector2 node_offsets[9] = {
        {-cf, cf},     // 1 (Down-Left)
        {0.0F, 1.0F},  // 2 (Down)
        {cf, cf},      // 3 (Down-Right)
        {-1.0F, 0.0F}, // 4 (Left)
        {0.0F, 0.0F},  // 5 (Neutral)
        {1.0F, 0.0F},  // 6 (Right)
        {-cf, -cf},    // 7 (Up-Left)
        {0.0F, -1.0F}, // 8 (Up)
        {cf, -cf},     // 9 (Up-Right)
    };
	// stuff needed for rendering action buttons
    std::vector<DirectionChange> transitions;
	std::vector<ButtonIcon> active_icons;
	std::bitset<4> prev_state; // to only draw the icon on press and not in later nodes
	std::array<Texture2D, 4> action_textures = {};
    // ---------- compass methods
    Node& get_node(int numpad_direction) {
        assert(numpad_direction >= 1 && numpad_direction <= 9);
        return nodes[numpad_direction - 1];
    }
	void load_textures();
	void unload_textures();
    //void update_layout(Vector2 center, float radius);
    // draws the transition comet on state change
    void draw_comet(Vector2 start, Vector2 end, float life, Color color);
    // draws the arrowhead of the transition comet
    void draw_direction_indicator(Vector2 start, Vector2 end, float life, Color color);
	void draw_action_icons(const Vector2 node_positions[9]);
    void draw(Rectangle bounds);
    void update(InputState state, float delta_time);
};
