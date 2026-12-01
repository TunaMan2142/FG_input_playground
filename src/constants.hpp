#pragma once
#include "raylib.h"
#include <array>
//namespace fg {
namespace dir {

enum direction { UP = 0, DOWN = 1, LEFT = 2, RIGHT = 3 };
}
namespace btn {
enum button { D = 0, A = 1, B = 2, C = 3 };
}
// structs
struct Edge {
  int origin;
  int destination;
};

// Global Constants
constexpr int window_height = 900;
constexpr int window_width = 1200;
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
//}