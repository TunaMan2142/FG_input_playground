#include "raylib.h"
#include <bitset>
#include <iostream>
#include <string>
namespace dir {
enum direction { UP = 0, DOWN = 1, LEFT = 2, RIGHT = 3 };
}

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
    if (IsGamepadAvailable(i)) {
      return i;
    }
  }
  std::cout << "no controllers available\n";
  return -1;
}
int main() {

  //		window parameters
  //-----------------------------------//
  const int window_height = 600;
  const int window_width = 800;
  InitWindow(window_width, window_height, "FG Input Reader");
  SetTargetFPS(60);
  //-----------------------------------//

  //		main operation loop

  while (!WindowShouldClose()) {
    // input check logic before drawing a frame
    std::bitset<4> pos;
    // Check if the raw joystick exists, regardless of whether Raylib recognized
    // its button layout
    if (IsGamepadAvailable(2)) {
      std::cout << "Recognized gamepad: " << GetGamepadName(2) << std::endl;
    } else {
      // Raylib might see the device internally but refuse to flag it as an
      // active gamepad
      std::cout << "Device 0 not recognized as standard gamepad" << std::endl;
    }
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

    std::string text = "direction:\t" + std::to_string(SOCD_Cleaner(pos));

    ClearBackground(LIGHTGRAY);
    DrawText(text.c_str(), 190, 200, 20, BLACK);
    EndDrawing();
  }
  CloseWindow();
  return 0;
}
