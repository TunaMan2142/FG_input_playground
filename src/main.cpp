#include "constants.hpp"
#include "input/input_state.hpp"
#include "input/socd.hpp"
#include "raylib.h"
#include "ui/compass.hpp"
#include "ui/input_history.hpp"
#include <bitset>
#include <cassert>
#include <iostream>
#include <string>
#include <string_view>

// rewrite this to make it work on different operating systems, look into linux
// users having to be members of the input group, see if there is a workaround
// that omits that
// generally id = 0 seems to work on windows, I guess this needs an OS flag and
// a separate function for Linux and Windows based systems to account for
// differences in device enumeration
int check_available_controllers() {
    int gamepad = -1;
    for (int i = 0; i <= 16; ++i) {
        const char* name = GetGamepadName(i);
        if (name != nullptr) {
            if (IsGamepadAvailable(i) && std::string_view(name) == "Microsoft X-Box 360 pad") {
                // name assgnment of gamepad works on xbox360 controllers for linux
                // under this name
                // have to check if this or the previous name is right for windows
                // this is probably getting scrapped later anyway
                return i;
            }
        }
    }
    //  std::cout << "no controllers available\n";
    return -1;
};
// entry point
int main() {
    //		window parameters
    //-----------------------------------//
    InitWindow(window_width, window_height, "FG Input Reader");
    if (!IsWindowReady()) {
        std::cerr << "Failed to initialize window, Check GPU Driver" << std::endl;
        return 1;
    }
    // EVERY ACTION THAT REQUIRES LOADING ANYTHING THAT IS DISPLAYED GOES BELOW
    // THIS
    SetTargetFPS(60);
    Compass compass_obj = Compass();
    InputHistory history_obj = InputHistory();
    compass_obj.init_nodes(screen_center, compass_obj.radius);
    history_obj.load_textures();
    // Load Textures for input history directions and action button states (active
    //-----------------------------------//
    // TODO:
    // 2. load textures for all 4 action buttons next up
    // loading
    // 4. replace top action indicator with a history entry with colored icons for
    // active and grayed-out for inactive
    // 5. figure out how to make the window capture properly in obs
    // 6. make the window elements dynamically resizeable and draggable
    // 7. enable the user to select a controller from an inventory drop down list
    // 8. enable color customization for colored elements
    // 9. enable saving the settings to persist on restart
    // 10.enable the option to make the window transparent to be used as an
    // overlay in obs

    //		main operation loop

    while (!WindowShouldClose()) {

        BeginDrawing();
        int gamepad = check_available_controllers();
        // int gamepad = 0;
        //  only works on windows due to linux gamepad directory being filled with
        //  weird crap
        //	gamepad implementation
        std::bitset<4> pos;
        pos[dir::UP] = IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_UP);
        pos[dir::DOWN] = IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_DOWN);
        pos[dir::LEFT] = IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_LEFT);
        pos[dir::RIGHT] = IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_RIGHT);
        /* keyboard implementation for debugging
            pos[dir::UP]	= IsKeyPressed(KEY_UP);
            pos[dir::DOWN]	= IsKeyPressed(KEY_DOWN);
            pos[dir::LEFT]	= IsKeyPressed(KEY_LEFT);
            pos[dir::RIGHT]	= IsKeyPressed(KEY_RIGHT);
    */
        int active_dir = socd_cleaner(pos);
        // this needs to be done with a function that loads the config set in config.json and loads a button
        // configuration + display settings
        std::bitset<4> buttons;
        buttons[btn::D] = IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_RIGHT_FACE_DOWN);
        buttons[btn::A] = IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_RIGHT_FACE_LEFT);
        buttons[btn::B] = IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_RIGHT_FACE_UP);
        buttons[btn::C] = IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_TRIGGER_1);
        InputState controller_state = InputState(active_dir, buttons);
        std::string text = buttons.to_string();

        compass_obj.update(controller_state, GetFrameTime());
        history_obj.update(controller_state);
        ClearBackground(GRAY);
        compass_obj.draw();
        history_obj.draw();
        DrawText(text.c_str(), (window_width - 50) / 2, 10, 50, BLUE);
        // draw a standard xy cross with cardinal directions with offset from
        // center of 1u draw a cross for the conjoined directions with offset from
        // center 0.9u fo tthe GGST curved compass effect
        EndDrawing();
    }
    history_obj.unload_textures();
    CloseWindow();
    return 0;
}
