#pragma once
#include "constants.hpp"
#include "input/input_state.hpp"
#include "raylib.h"
#include <array>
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
    int node_id;
    Vector2 position;
    float light_intensity;
};
struct Compass {
    std::array<Node, 9> nodes;
    int current_direction = 5;
    int previous_direction = 5;
    const float radius = window_width * 0.25;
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
    std::vector<DirectionChange> transitions;
    // ---------- compass methods
    Node& get_node(int numpad_direction) {
        assert(numpad_direction >= 1 && numpad_direction <= 9);
        return nodes[numpad_direction - 1];
    }
    void init_nodes(Vector2 center, float radius);
    // draws the transition comet on state change
    void draw_comet(Vector2 start, Vector2 end, float life, Color color);
    // draws the arrowhead of the transition comet
    void draw_direction_indicator(Vector2 start, Vector2 end, float life, Color color);
    void draw();
    void update(InputState state, float delta_time);
};
