#include "ui/compass.hpp"
#include "constants.hpp"
#include "input/input_state.hpp"
#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>

void Compass::draw_action_icons(const Vector2 node_positions[9]) {
    for (const auto& icon : active_icons) {
        // Calculate position based on where it spawned
        Vector2 draw_pos = node_positions[icon.node_id - 1];

        DrawTextureEx(action_textures[icon.button_id], draw_pos, 0.0F, 0.15F,
                      Fade(WHITE, std::clamp(icon.life, 0.0F, 1.0F)));
    }
}
void Compass::load_textures() {
    for (int i = 0; i < 4; ++i) {
        std::string filename = std::string(ASSETS_PATH) + "melty_" + button_names[i] + "_button.png";
        Image img = LoadImage(filename.c_str());
        if (IsImageValid(img)) {
            action_textures[i] = LoadTextureFromImage(img);
            UnloadImage(img);
        } else {
            std::cerr << "failed to load texture: " << filename << '\n';
            action_textures[i] = LoadTextureFromImage(GenImageColor(32, 32, BLANK));
        }
    }
}
void Compass::unload_textures() {
    for (auto& tex : action_textures) {
        UnloadTexture(tex);
    }
}
void Compass::draw_comet(Vector2 start, Vector2 end, float life, Color color) {
    constexpr int slices = 20; // how many segments should the comet trail have, more = smoother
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
// this draws the small arrowhead at the tip of the comet
void Compass::draw_direction_indicator(Vector2 start, Vector2 end, float life, Color color) {
    Vector2 direction_vector = Vector2Subtract(end, start);
    float length = sqrt(pow(direction_vector.x, 2) + pow(direction_vector.y, 2));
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
void Compass::draw(Rectangle bounds) {
    // calculate center of drawing contaier
    float center_x = bounds.x + (bounds.width / 2.0F);
    float center_y = bounds.y + (bounds.height / 2.0F);
    // scaling 
    float scale = bounds.width / (base_radius * 2.0F);
    // transformation matrix
    rlPushMatrix();
    // linear transformation
    rlTranslatef(center_x, center_y, 0.0F);
    // linear scale
    rlScalef(scale, scale, 1.0F);
    // everything below assumes origin at (0, 0)
    // calculate local nodes positions
    Vector2 node_positions[9] = {};
    for (int i = 0; i < 9; ++i){
        node_positions[i].x = node_offsets[i].x * base_radius;
        node_positions[i].y = node_offsets[i].y * base_radius;
    }
    // static gray edges between nodes
    for (const auto& edge : static_edges) {
        Vector2 p1 = node_positions[edge.origin - 1];
        Vector2 p2 = node_positions[edge.destination - 1];
        // apply scaling to drawn elements
        DrawLineEx(p1, p2, 5.0F, Fade(DARKGRAY, 0.4F));
    }
    // green transition comet on direction change
    for (const auto& transition : transitions) {
        Vector2 start = node_positions[transition.source - 1];
        Vector2 end = node_positions[transition.destination - 1];
        draw_comet(start, end, transition.life, transition.trail_color);
    }
    // static gray nodes
    for (int i = 0; i < 9; ++i) {
        DrawCircleV(node_positions[i], 20.0F, DARKGRAY);
    }
    // draw the triangle thingy
    for (const auto& transition : transitions) {
        Vector2 start = node_positions[transition.source - 1];
        Vector2 end = node_positions[transition.destination - 1];
        draw_direction_indicator(start, end, transition.life, transition.trail_color);
    }
    // light up active node
    for (int i = 0; i < 9; ++i) {
        if (nodes[i].light_intensity > 0.0F) {
            DrawCircleV(node_positions[i], (20.0F + (4.0F * nodes[i].light_intensity)), Fade(BLUE, nodes[i].light_intensity));
        }
    }
    draw_action_icons(node_positions);
    rlPopMatrix();
    // for debug
    //DrawRectangleLinesEx(bounds, 2.0F, RED);
};
void Compass::update(InputState state,
                     float delta_time) { // delta time via GetFrameTime();
    if (state.active_direction != current_direction) {
        previous_direction = current_direction;
        current_direction = state.active_direction;
        // add new direction change to transitions vector
        DirectionChange transition = DirectionChange(previous_direction, state.active_direction);
        transitions.push_back(transition);
        // if an action button was pressed pass a texture to said button by reference to the drawing function
        // and have it replace the static color circle with that texture scaled to 1.2x node size
    };
    // iterate over direction changes in transitions vector and decrease light
    // intensity
    for (auto& node : nodes) {
        if (node.node_id == state.active_direction) {
            node.light_intensity = 1.0F;
        } else {
            node.light_intensity = std::max(0.0F, node.light_intensity - (decay_rate * delta_time));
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
    };
    // button icon spawning logic
    for (int i = 0; i < 4; ++i) {
        if (state.action_buttons[i] && !prev_state[i]) {
            active_icons.push_back(ButtonIcon{
                i,
                state.active_direction,
                1.0F,
                2.0F,
            }); // add icon with id, position in activation moment, fade time, life
        }
    }
    prev_state = state.action_buttons;
    for (int i = 0; i < size(active_icons);) {
        active_icons[i].life -= (active_icons[i].decay_rate * delta_time);
        if (active_icons[i].life <= 0.0F) {
            active_icons[i] = active_icons.back();
            active_icons.pop_back();
        } else {
            ++i;
        }
        // render active icons fade by life
        //
        // decrease their lifetime - decay rate
        // remove ones with lifetime < 0 from the active_icons vector
    }
};
