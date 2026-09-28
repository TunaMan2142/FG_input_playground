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
  int x = static_cast<int>(pos[dir::LEFT]) - static_cast<int>(pos[dir::RIGHT]);
  int y = static_cast<int>(pos[dir::DOWN]) - static_cast<int>(pos[dir::UP]);

  return (5 + x - 3 * y);
};
int main() {

  //		window parameters
  //-----------------------------------//
  const int window_height = 600;
  const int window_width = 800;
  InitWindow(window_width, window_height, "FG Input Reader");
  SetTargetFPS(60);
  //-----------------------------------//

  int gamepad = 0;
  //		main operation loop

  while (!WindowShouldClose()) {
    // input check logic before drawing a frame
    std::bitset<4> pos;

    //	gamepad implementation
    pos[dir::UP] = IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_UP);
    pos[dir::DOWN] =
        IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_DOWN);
    pos[dir::LEFT] =
        IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_LEFT);
    pos[dir::RIGHT] =
        IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_RIGHT);

		std::string text = "direction:\t" + std::to_string(SOCD_Cleaner(pos));
    /* keyboard implementation for debugging
    pos[dir::UP]	= IsKeyPressed(KEY_UP);
    pos[dir::DOWN]	= IsKeyPressed(KEY_DOWN);
    pos[dir::LEFT]	= IsKeyPressed(KEY_LEFT);
    pos[dir::RIGHT]	= IsKeyPressed(KEY_RIGHT);
    */

    BeginDrawing();
    ClearBackground(LIGHTGRAY);
    DrawText(text.c_str(), 190, 200, 20, BLACK);
    EndDrawing();
  }
  CloseWindow();
  return 0;
}
