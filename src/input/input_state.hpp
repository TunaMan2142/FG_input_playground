#pragma once
#include <bitset>

struct InputState {
    int active_direction; // this can be from 1 - 9
    std::bitset<4> action_buttons;
    // last state vs current state comparison thing
    // comparison operator overloading to check if 2 objects of this type are
    // identical between frames (for input history)
    bool operator==(const InputState& other) const {
        return active_direction == other.active_direction && action_buttons == other.action_buttons;
    }
    bool operator!=(const InputState& other) const { return !(*this == other); }
    InputState(int direction, std::bitset<4> buttons) {
        active_direction = direction;
        action_buttons = buttons;
    };
};
struct InputRecord {
    InputState state;
    int frame_count;
};
