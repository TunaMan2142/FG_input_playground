#include "assert.h"
#include "raylib.h"
#include "raymath.h"
#include <algorithm>
#include <array>
#include <bitset>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
struct Edge {
  int origin;
  int destination;
};

// Global Constants
constexpr int window_height = 900;
constexpr int window_width = 1200;
constexpr float decay_rate = 5.0f;
static constexpr std::array<Edge, 16> static_edges = {{// outside perimeter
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
                                                       {5, 9}}};

Vector2 screen_center = {static_cast<float>(window_width) / 2,
                         static_cast<float>(window_height) / 2};
namespace dir {
enum direction { UP = 0, DOWN = 1, LEFT = 2, RIGHT = 3 };
}

// Global Functions
int SOCD_Cleaner(std::bitset<4> pos) {
  // pass by value to modify whatever the bits are directly
  if (pos[dir::UP] == pos[dir::DOWN]) {
    pos.reset(dir::UP);
    pos.reset(dir::DOWN);
  }
  if (pos[dir::LEFT] == pos[dir::RIGHT]) {
    pos.reset(dir::LEFT);
    pos.reset(dir::RIGHT);
  }
  // map the positions to an {x, y} pair where x, y are in {-1, 0, 1} to map
  // into 1-9 integers numpad notation
  int x = static_cast<int>(pos[dir::RIGHT]) - static_cast<int>(pos[dir::LEFT]);
  int y = static_cast<int>(pos[dir::DOWN]) - static_cast<int>(pos[dir::UP]);

  return (5 + x - 3 * y);
};
int check_available_controllers() {
  int gamepad = -1;
  for (int i = 0; i <= 16; ++i) {
    const char *name = GetGamepadName(i);
    if (name != nullptr) {
      if (IsGamepadAvailable(i) &&
          std::string_view(name) == "Microsoft X-Box 360 pad") {
        return i;
      }
    }
  }
  //  std::cout << "no controllers available\n";
  return -1;
};
// structs
struct Direction_change {
  int source;
  int destination;
  Color trail_color;
  float life;
  float decay_rate;
  Direction_change(int from, int to) {
    source = from;
    destination = to;
    trail_color = LIME;
    life = 2.0f;
    decay_rate = 8.0f;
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
  const float k = 0.85; // adjusts the curvature of the compass shape
  const Vector2 node_offsets[9] = {
      {-k, k},       // 1 (Down-Left)
      {0.0f, 1.0f},  // 2 (Down)
      {k, k},        // 3 (Down-Right)
      {-1.0f, 0.0f}, // 4 (Left)
      {0.0f, 0.0f},  // 5 (Neutral)
      {1.0f, 0.0f},  // 6 (Right)
      {-k, -k},      // 7 (Up-Left)
      {0.0f, -1.0f}, // 8 (Up)
      {k, -k}        // 9 (Up-Right)
  };
  std::vector<Direction_change> transitions;
  // ---------- compass methods
  Node &GetNode(int numpad_direction) {
    assert(numpad_direction >= 1 && numpad_direction <= 9);
    return nodes[numpad_direction - 1];
  }
  void init_nodes(Vector2 center, float radius) {
    for (int i = 0; i < 9; ++i) {
      nodes[i].node_id = i + 1;
      nodes[i].light_intensity = 0.0f;
      // position calculation
      nodes[i].position.x = center.x + (node_offsets[i].x * radius);
      nodes[i].position.y = center.y + (node_offsets[i].y * radius);
    };
  }
  void draw_comet(Vector2 start, Vector2 end, float life, Color color) {
    constexpr int SLICES = 20;
    for (int s = 0; s < SLICES; ++s) {
      float t0 = static_cast<float>(s) / SLICES;
      float t1 = static_cast<float>(s + 1) / SLICES;

      // calculate the start and end of a slice
      Vector2 point_s = {start.x + t0 * (end.x - start.x),
                         start.y + t0 * (end.y - start.y)};
      Vector2 point_e = {start.x + t1 * (end.x - start.x),
                         start.y + t1 * (end.y - start.y)};
      // calculate visuals for the comet
      float thickness = (1.0f + 4.5f * t1);
      float alpha = life * (0.15f + 0.85f * t1);
      // draw comet
      DrawLineEx(point_s, point_e, thickness, Fade(color, alpha));
    };
  };
  void draw_direction_indicator(Vector2 start, Vector2 end, float life,
                                Color color) {
    Vector2 direction_vector = Vector2Subtract(end, start);
    float length =
        sqrt(pow(direction_vector.x, 2) + pow(direction_vector.y, 2));
    if (length < 0.001f)
      return;
    Vector2 normalized = {(direction_vector.x / length),
                          (direction_vector.y / length)};
    Vector2 perpendicular = {-normalized.y, normalized.x};
    // parameters change this later when doing responsive layout and on the fly
    // adjustments
    constexpr float target_node_radius = 14.0f;
    constexpr float arrow_length = 14.0f;
    constexpr float arrow_half_width = 7.0f;
    // triangle drawing stuff
    // tip of the triangle
    Vector2 v_tip = {end.x - normalized.x * target_node_radius,
                     end.y - normalized.y * target_node_radius};
    // center point of the triangle base
    Vector2 base_center = {v_tip.x - normalized.x * arrow_length,
                           v_tip.y - normalized.y * arrow_length};
    // left tip of the base
    Vector2 v_left = {base_center.x + perpendicular.x * arrow_half_width,
                      base_center.y + perpendicular.y * arrow_half_width};
    // right tip of the base
    Vector2 v_right = {base_center.x - perpendicular.x * arrow_half_width,
                       base_center.y - perpendicular.y * arrow_half_width};
    float alpha = std::clamp(life, 0.0f, 1.0f);
    DrawTriangle(v_tip, v_right, v_left, Fade(color, alpha));
  };
  void Draw() {
    for (const auto &edge : static_edges) {
      Vector2 p1 = GetNode(edge.origin).position;
      Vector2 p2 = GetNode(edge.destination).position;
      DrawLineEx(p1, p2, 2.5f, Fade(DARKGRAY, 0.4f));
    }
    for (const auto &transition : transitions) {
      Vector2 start = GetNode(transition.source).position;
      Vector2 end = GetNode(transition.destination).position;
      draw_comet(start, end, transition.life, transition.trail_color);
    };
    for (const auto &node : nodes) {
      DrawCircleV(node.position, 14, DARKGRAY);
    };
    // draw the triangle thingy
    for (const auto &transition : transitions) {
      Vector2 start = GetNode(transition.source).position;
      Vector2 end = GetNode(transition.destination).position;
      draw_direction_indicator(start, end, transition.life,
                               transition.trail_color);
    };
    for (const auto &node : nodes) {
      if (node.light_intensity > 0.0f) {
        DrawCircleV(node.position, 14.0f + 4.0f * node.light_intensity,
                    Fade(BLUE, node.light_intensity));
      };
    };
  };
  void Update(int active_direction,
              float delta_time) { // delta time via GetFrameTime();
    if (active_direction != current_direction) {
      previous_direction = current_direction;
      current_direction = active_direction;
      // add new direction change to transitions vector
      Direction_change transition =
          Direction_change(previous_direction, active_direction);
      transitions.push_back(transition);
    };
    // iterate over direction changes in transitions vector and decrease light
    // intensity
    for (auto &node : nodes) {
      if (node.node_id == active_direction) {
        node.light_intensity = 1.0f;
      } else {
        node.light_intensity =
            std::max(0.0f, node.light_intensity - (decay_rate * delta_time));
      }
    };
    // lifetime or delete upon depletion
    for (size_t i = 0; i < transitions.size();) {
      transitions[i].life -= (transitions[i].decay_rate * delta_time);
      if (transitions[i].life <= 0.0f) {
        transitions[i] = transitions.back();
        transitions.pop_back();
      } else {
        ++i;
      };
    }
  };
};
// entry point
int main() {

  //		window parameters
  //-----------------------------------//
  InitWindow(window_width, window_height, "FG Input Reader");
  SetTargetFPS(60);
  Compass Compass_obj = Compass();
  Compass_obj.init_nodes(screen_center, Compass_obj.radius);
  //-----------------------------------//

  //		main operation loop

  while (!WindowShouldClose()) {
    std::bitset<4> pos;
    /* keyboard implementation for debugging
pos[dir::UP]	= IsKeyPressed(KEY_UP);
pos[dir::DOWN]	= IsKeyPressed(KEY_DOWN);
pos[dir::LEFT]	= IsKeyPressed(KEY_LEFT);
pos[dir::RIGHT]	= IsKeyPressed(KEY_RIGHT);
*/

    BeginDrawing();
    int gamepad = check_available_controllers();
    //	gamepad implementation
    pos[dir::UP] = IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_UP);
    pos[dir::DOWN] =
        IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_DOWN);
    pos[dir::LEFT] =
        IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_LEFT);
    pos[dir::RIGHT] =
        IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_RIGHT);

    int active_dir = SOCD_Cleaner(pos);
    std::string text = "direction:\t" + (std::to_string(SOCD_Cleaner(pos)) +
                                         '\t' + GetGamepadName(gamepad));

    Compass_obj.Update(active_dir, GetFrameTime());
    ClearBackground(GRAY);
    Compass_obj.Draw();
    // draw a standard xy croaa with cardinal directions with offset from
    // center of 1u draw a crozz for the conjoined directions with offset from
    // center 0.9u fo tthe GGST curved compass effect
    //
    // DrawText(text.c_str(), window_height / 2, window_width / 2, 20, BLACK);

    EndDrawing();
  }
  CloseWindow();
  return 0;
}
