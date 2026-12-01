#pragma once
#include "raylib.h"
#include <array>
#include <string>

namespace dir {
enum direction { UP = 0, DOWN = 1, LEFT = 2, RIGHT = 3 };
}
namespace btn {
enum button { D = 0, A = 1, B = 2, C = 3 };
}
struct Edge { // the grey lines between compass nodes
    int origin;
    int destination;
};
const std::string button_names[] = {"D", "A", "B", "C"}; // this will later be passed by the json I assume
const Color inactive_tint = {100, 100, 100, 180};
const float button_x_offsets[4] = {0.0F, 1.0F, 2.0F, 3.0F};
const float button_y_offsets[4] = {0.7F, 0.0F, 0.0F, 0.0F};

constexpr int window_height = 1080;
constexpr int window_width = 1920;
constexpr float decay_rate = 5.0F;
inline constexpr std::array<Edge, 16> static_edges = {
    {
        // outside perimeter
        {7, 8},
        {8, 9},
        {9, 6},
        {6, 3},
        {3, 2},
        {2, 1},
        {1, 4},
        {4, 7},
        // neutral origin
        {5, 1},
        {5, 2},
        {5, 3},
        {5, 4},
        {5, 6},
        {5, 7},
        {5, 8},
        {5, 9},
    },
};

inline Vector2 screen_center = {
    static_cast<float>(window_width) / 2.0F,
    static_cast<float>(window_height) / 2.0F,
};
