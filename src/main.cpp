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
#include "constants.hpp"
#include "input/input_state.hpp"
#include "input/socd.hpp"
#include "ui/compass.hpp"
#include "ui/input_history.hpp"
// custom namespaces

// Global Functions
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
// Input history struct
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
