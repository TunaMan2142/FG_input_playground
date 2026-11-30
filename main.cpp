#include "raylib.h"
#include "raymath.h"
#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <cmath>
#include <deque>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
// custom namespaces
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
struct InputState {
  int active_direction; // this can be from 1 - 9
  std::bitset<4> action_buttons;
  // last state vs current state comparison thing
  // comparison operator overloading to check if 2 objects of this type are
  // identical between frames (for input history)
  bool operator==(const InputState &other) const {
    return active_direction == other.active_direction &&
           action_buttons == other.action_buttons;
  }
  bool operator!=(const InputState &other) const { return !(*this == other); }
  InputState(int direction, std::bitset<4> buttons) {
    active_direction = direction;
    action_buttons = buttons;
  };
};
struct InputRecord {
  InputState state;
  int frame_count;
};

// Global Constants
constexpr int window_height = 900;
constexpr int window_width = 1200;
constexpr float decay_rate = 5.0F;
static constexpr std::array<Edge, 16> static_edges = {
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

Vector2 screen_center = {
    static_cast<float>(window_width) / 2,
    static_cast<float>(window_height) / 2,
};

// Global Functions
int socd_cleaner(std::bitset<4> pos) {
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
  //	|	(-1, -1)	(0, -1)		(1, -1)		|
  //	|	(-1, 0)		(0, 0)		(1, 0)		|
  //	|	(-1, 1)		(0, 1)		(1, 1)		|
  //
  //			|
  //			V
  //	|	7	8	9	|
  //	|	4	5	6	|
  //	|	1	2	3	|

  return (5 + x - (3 * y));
};
// rewrite this to make it work on different operating systems, look into linux
// users having to be members of the input group, see if there is a workaround
// that omits that
// generally id = 0 seems to work on windows, I guess this needs an OS flag and
// a separate function for Linux and Windows based systems to account for
// differences in device enumeration
int check_available_controllers() {
  int gamepad = -1;
  for (int i = 0; i <= 16; ++i) {
    const char *name = GetGamepadName(i);
    if (name != nullptr) {
      if (IsGamepadAvailable(i) && 
          std::string_view(name) == "Microsoft X-Box 360 pad") {
        // have to check if this or the previous name is right for windows
        // this is probably getting scrapped later anyway
        return i;
      }
    }
  }
  //  std::cout << "no controllers available\n";
  return -1;
};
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
  Node &get_node(int numpad_direction) {
    assert(numpad_direction >= 1 && numpad_direction <= 9);
    return nodes[numpad_direction - 1];
  }
  void init_nodes(Vector2 center, float radius) {
    for (int i = 0; i < 9; ++i) {
      nodes[i].node_id = i + 1;
      nodes[i].light_intensity = 0.0F;
      // position calculation
      nodes[i].position.x = center.x + (node_offsets[i].x * radius);
      nodes[i].position.y = center.y + (node_offsets[i].y * radius);
    };
  }
  // draws the transition comet on state change
  void draw_comet(Vector2 start, Vector2 end, float life, Color color) {
    constexpr int slices =
        20; // how many segments should the comet trail have, more = smoother
    for (int s = 0; s < slices; ++s) {
      float t0 = static_cast<float>(s) / slices;
      float t1 = static_cast<float>(s + 1) / slices;
      // calculate the start and end of a slice
      Vector2 point_s = {
          start.x + (t0 * (end.x - start.x)),
          start.y + (t0 * (end.y - start.y)),
      };
      Vector2 point_e = {
          start.x + (t1 * (end.x - start.x)),
          start.y + (t1 * (end.y - start.y)),
      };
      // calculate visuals for the comet
      float thickness = (1.0F + (4.5F * t1));
      float alpha = life * (0.15F + (0.85F * t1));
      // draw comet
      DrawLineEx(point_s, point_e, thickness, Fade(color, alpha));
    };
  };
  // draws the arrowhead of the transition comet
  void draw_direction_indicator(Vector2 start, Vector2 end, float life,
                                Color color) {
    Vector2 direction_vector = Vector2Subtract(end, start);
    float length =
        sqrt(pow(direction_vector.x, 2) + pow(direction_vector.y, 2));
    if (length < 0.001F) {
      return;
    }
    Vector2 normalized = {
        (direction_vector.x / length),
        (direction_vector.y / length),
    };
    Vector2 perpendicular = {-normalized.y, normalized.x};
    // parameters change this later when doing responsive layout and on the fly
    // adjustments
    constexpr float target_node_radius = 14.0F;
    constexpr float arrow_length = 20.0F;
    constexpr float arrow_half_width = 10.0F;
    // triangle drawing stuff
    // tip of the triangle
    Vector2 v_tip = {
        end.x - (normalized.x * target_node_radius),
        end.y - (normalized.y * target_node_radius),
    };
    // center point of the triangle base
    Vector2 base_center = {
        v_tip.x - (normalized.x * arrow_length),
        v_tip.y - (normalized.y * arrow_length),
    };
    // left tip of the base
    Vector2 v_left = {
        base_center.x + (perpendicular.x * arrow_half_width),
        base_center.y + (perpendicular.y * arrow_half_width),
    };
    // right tip of the base
    Vector2 v_right = {
        base_center.x - (perpendicular.x * arrow_half_width),
        base_center.y - (perpendicular.y * arrow_half_width),
    };
    float alpha = std::clamp(life, 0.0F, 1.0F);
    DrawTriangle(v_tip, v_right, v_left, Fade(color, alpha));
  };
  void draw() {
    for (const auto &edge : static_edges) {
      Vector2 p1 = get_node(edge.origin).position;
      Vector2 p2 = get_node(edge.destination).position;
      DrawLineEx(p1, p2, 2.5F, Fade(DARKGRAY, 0.4F));
    }
    for (const auto &transition : transitions) {
      Vector2 start = get_node(transition.source).position;
      Vector2 end = get_node(transition.destination).position;
      draw_comet(start, end, transition.life, transition.trail_color);
    };
    for (const auto &node : nodes) {
      DrawCircleV(node.position, 14, DARKGRAY);
    };
    // draw the triangle thingy
    for (const auto &transition : transitions) {
      Vector2 start = get_node(transition.source).position;
      Vector2 end = get_node(transition.destination).position;
      draw_direction_indicator(start, end, transition.life,
                               transition.trail_color);
    };
    for (const auto &node : nodes) {
      if (node.light_intensity > 0.0F) {
        DrawCircleV(node.position, 14.0F + (4.0F * node.light_intensity),
                    Fade(BLUE, node.light_intensity));
      };
    };
  };
  void update(InputState state,
              float delta_time) { // delta time via GetFrameTime();
    if (state.active_direction != current_direction) {
      previous_direction = current_direction;
      current_direction = state.active_direction;
      // add new direction change to transitions vector
      DirectionChange transition =
          DirectionChange(previous_direction, state.active_direction);
      transitions.push_back(transition);
    };
    // iterate over direction changes in transitions vector and decrease light
    // intensity
    for (auto &node : nodes) {
      if (node.node_id == state.active_direction) {
        node.light_intensity = 1.0F;
      } else {
        node.light_intensity =
            std::max(0.0F, node.light_intensity - (decay_rate * delta_time));
      }
    };
    // lifetime or delete upon depletion
    for (int i = 0; i < transitions.size();) {
      transitions[i].life -= (transitions[i].decay_rate * delta_time);
      if (transitions[i].life <= 0.0F) {
        transitions[i] = transitions.back();
        transitions.pop_back();
      } else {
        ++i;
      };
    }
  };
};
// Input history struct
struct InputHistory {
  std::deque<InputRecord> records;
  int max_records = 12;
  Vector2 origin_point = {20.0F, 20.0F};
  float row_height = 70.0F;
  float row_width = 240.0F;
  std::array<Texture2D, 9> direction_textures;

  // this is experimental it will look better later on
  void load_textures() {
    for (int i = 0; i < 9; ++i){
      std::string filename = "dir_" + std::to_string(i + 1) + "_white.png";
      Image img = LoadImage(filename.c_str());
      if (IsImageValid(img)) {
        direction_textures[i] = LoadTextureFromImage(img);
        UnloadImage(img);
      }
      else{
        std::cerr << "failed to load texture: " << filename << '\n';
        direction_textures[i] = LoadTextureFromImage(GenImageColor(32, 32, BLANK));
      }
    }
  }
  void unload_textures(){
    for (auto& tex : direction_textures){
      UnloadTexture(tex);
    }
  }
  
  // if current_state != records.front().state;
  void update(const InputState &current_state) {
    if (records.empty()) {
      // initializer list lmao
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
  void draw() {
    Rectangle history_background = {origin_point.x, origin_point.y,
                                    row_width + 8.0F,
                                    max_records * row_height + 4.0F};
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
      // for drawing actions need to put all 4 buttons on display always and only modify the active ones each frame so flow is like:
      // initialize all 4, iterate over all action_textures check if state.bitset[i] == 1 ? render color : render faded+dark
      // then draw all 4 to the screen with D slightly offset downwards, this will take a bunch of space so it's best we expand the scroller width 
      // draw direction
      DrawTextureEx(direction_textures[dir_tex_index], {(origin_point.x + entry_bg.width) / 5, (origin_point.y + (row_height / 3) + (row_height * i))}, 0.0F, 0.5F, WHITE);
      // draw action
      DrawTextureEX()
      //DrawText(std::to_string(records[i].state.active_direction).c_str(),
      //         (origin_point.x + entry_bg.width) / 5,
      //         (origin_point.y + (row_height / 3) + (row_height * i)), 50,
      //         BLUE);
      // draw frame counter
      DrawText(std::to_string(records[i].frame_count).c_str(),
               (origin_point.x + (3 * (entry_bg.width / 5))),
               (origin_point.y + (row_height / 3) + (row_height * i)), 50,
               BLACK);
      };
    };
  };
// entry point
int main() {

  //		window parameters
  //-----------------------------------//
  InitWindow(window_width, window_height, "FG Input Reader");
  // EVERY ACTION THAT REQUIRES LOADING GOES BELOW THIS 
  SetTargetFPS(60);
  Compass compass_obj = Compass();
  InputHistory history_obj = InputHistory();
  compass_obj.init_nodes(screen_center, compass_obj.radius);

  history_obj.load_textures();
  //Load Textures for input history directions and action button states (active | inactive{darken + opacity 0.75}) //
  //should I just have 9 images instead of rotating them on load?
 






  //-----------------------------------//
  //TODO:
  //1. load textures for all 9 directions from the compass
  //2. load textures for all 4 action buttons DONE needs initialization and loading
  //3. replace number notation for history display with direction icon
  //4. replace top action indicator with a history entry with colored icons for active and grayed-out for inactive
  //5. figure out how to make the window capture properly in obs
  //6. make the window elements dynamically resizeable and draggable
  //7. enable the user to select a controller from an inventory drop down list
  //8. enable color customization for colored elements
  //9. enable saving the settings to persist on restart
  //10.enable the option to make the window transparent to be used as an overlay in obs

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
    //int gamepad = check_available_controllers();
    int gamepad = 0;
    // only works on windows due to linux gamepad directory being filled with weird crap
    //	gamepad implementation
    pos[dir::UP] = IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_UP);
    pos[dir::DOWN] =
        IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_DOWN);
    pos[dir::LEFT] =
        IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_LEFT);
    pos[dir::RIGHT] =
        IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_RIGHT);

    int active_dir = socd_cleaner(pos);
    // have to wrap this bitset into a similar cleaning function as the SOCD
    // stuff to account for different layout or different games later
    std::bitset<4> buttons;
    buttons[btn::D] =
        IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_RIGHT_FACE_DOWN);
    buttons[btn::A] =
        IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_RIGHT_FACE_LEFT);
    buttons[btn::B] =
        IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_RIGHT_FACE_UP);
    buttons[btn::C] =
        IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_TRIGGER_1);
    // std::string text = "direction:\t" + (std::to_string(socd_cleaner(pos)) +
    //                                     '\t' + GetGamepadName(gamepad));
    InputState controller_state = InputState(active_dir, buttons);
    // std::string text = std::to_string(socd_cleaner(pos));
    std::string text = buttons.to_string();

    compass_obj.update(controller_state, GetFrameTime());
    history_obj.update(controller_state);
    ClearBackground(GRAY);
    compass_obj.draw();
    history_obj.draw();
    DrawText(text.c_str(), (window_width - 50) / 2, 10, 50, BLUE);
    // draw a standard xy croaa with cardinal directions with offset from
    // center of 1u draw a crozz for the conjoined directions with offset from
    // center 0.9u fo tthe GGST curved compass effect
    //
    // DrawText(text.c_str(), window_height / 2, window_width / 2, 20, BLACK);

    EndDrawing();
  }
  history_obj.unload_textures();
  CloseWindow();
  return 0;
}
