#include "constants.hpp"
#include "input/input_state.hpp"
#include "input/socd.hpp"
#include "raylib.h"
#include "ui/action_display.hpp"
#include "ui/compass.hpp"
#include "ui/display_container.hpp"
#include "ui/input_history.hpp"
#include <bitset>
#include <cassert>
#include <iostream>
#include <string_view>

int check_available_controllers() {
    int gamepad = -1;
#if defined(__linux__)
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
#elif defined(_WIN32)
    for (int i = 0; i <= 16; ++i) {
        if (IsGamepadAvailable(i)) {
            return i;
        }
    }
#endif
    return gamepad;
};
// entry point
int main() {
    //		window parameters
    //-----------------------------------//
    SetConfigFlags(FLAG_WINDOW_TRANSPARENT);
    SetWindowState(FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_TRANSPARENT);
    // idk if X11 likes transparent windows or not but after trying the bg is pitch black so I guess I have to try on
    // wayland? FLAG_WINDOW_TRANSPARENT, FLAG_WINDOW_UNDECORATED
    InitWindow(window_width, window_height, "FG Input Reader");
    if (!IsWindowReady()) {
        std::cerr << "Failed to initialize window, Check GPU Driver" << std::endl;
        return 1;
    }
    // EVERY ACTION THAT REQUIRES LOADING ANYTHING THAT IS DISPLAYED GOES BELOW
    // THIS
    SetTargetFPS(60);
    DisplayContainer history_container =
        DisplayContainer((Vector2){100, screen_center.y}, 400.0F, GetScreenHeight() - 100.0F, true, false);
    DisplayContainer compass_container = DisplayContainer(screen_center, 400.0F, 400.0F, true, true);
    DisplayContainer buttons_container =
        DisplayContainer((Vector2){screen_center.x / 3, screen_center.y / 2}, 600.0F, 400.0F, true, false);
    Compass compass_obj = Compass();
    InputHistory history_obj = InputHistory();
    ActionDisplay buttons_obj = ActionDisplay();
    history_obj.load_textures();
    compass_obj.load_textures();
    buttons_obj.load_textures();
    // Load Textures for input history directions and action button states (active
    //-----------------------------------//
    // TODO:
    // 5. figure out how to make the window capture properly in obs
    // 6. make the window elements dynamically resizeable and draggable
    // 7. enable the user to select a controller from an inventory drop down list
    // 8. enable color customization for colored elements
    // 9. enable saving the settings to persist on restart
    // 10.enable the option to make the window transparent to be used as an
    // overlay in obs

    //		main operation loop

    while (!WindowShouldClose()) {

        // collisions for UI manipulation have to lock this behind a keybind later to prevent unnecessary checks
        compass_container.handle_input(GetMousePosition());
        compass_container.update(GetMousePosition());

        history_container.handle_input(GetMousePosition());
        history_container.update(GetMousePosition());

        buttons_container.handle_input(GetMousePosition());
        buttons_container.update(GetMousePosition());
        // gamepad stuff
        static int gamepad = -1;
        if (gamepad == -1 || !IsGamepadAvailable(gamepad)) {
            gamepad = check_available_controllers();
        }
        if (gamepad != -1) {
            // gamepad mapping
            std::bitset<4> pos;
            pos[dir::UP] = IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_UP);
            pos[dir::DOWN] = IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_DOWN);
            pos[dir::LEFT] = IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_LEFT);
            pos[dir::RIGHT] = IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_FACE_RIGHT);
            // keyboard implementation for debugging
            //    pos[dir::UP]	= IsKeyPressed(KEY_UP);
            //    pos[dir::DOWN]	= IsKeyPressed(KEY_DOWN);
            //    pos[dir::LEFT]	= IsKeyPressed(KEY_LEFT);
            //    pos[dir::RIGHT]	= IsKeyPressed(KEY_RIGHT);
            // this needs to be done with a function that loads the config set in config.json and loads a button
            // configuration + display settings
            std::bitset<4> buttons;
            buttons[btn::D] = IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_RIGHT_FACE_DOWN);
            buttons[btn::A] = IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_RIGHT_FACE_LEFT);
            buttons[btn::B] = IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_RIGHT_FACE_UP);
            buttons[btn::C] = IsGamepadButtonDown(gamepad, GAMEPAD_BUTTON_LEFT_TRIGGER_1);
            int active_dir = socd_cleaner(pos);
            InputState controller_state = InputState(active_dir, buttons);
            compass_obj.update(controller_state, GetFrameTime());
            history_obj.update(controller_state);
            buttons_obj.update(controller_state);
        }

        // drawing logic

        BeginDrawing();
        ClearBackground(BLANK);
        if (compass_container.visible) {
            compass_obj.draw(compass_container.bounds);
            compass_container.draw_handles(GetMousePosition());
        }
        if (history_container.visible) {
            history_obj.draw(history_container.bounds);
            history_container.draw_handles(GetMousePosition());
        }
        if (buttons_container.visible) {
            buttons_obj.draw(buttons_container.bounds);
            buttons_container.draw_handles(GetMousePosition());
        }
        // if(history_container.visible){
        //     history_obj.draw(history_container.bounds);
        // }
        // define a DisplayContaier (rectangle) for each of the UI elements with origin height width and bool visible =
        // true | false draw the objects onto a texture load each texture into it's respecive container and draw
        // containers each frame each container has a handle in the bottom right corner and a border that appears on
        // hover compass has locked x:y aspect ratio modify the drawing methods to either return a texture2D object that
        // I can render inside the container or have them unaware of context and just scale the texture to container
        // size
        EndDrawing();
    }
    history_obj.unload_textures();
    compass_obj.unload_textures();
    buttons_obj.unload_textures();
    CloseWindow();
    return 0;
}
