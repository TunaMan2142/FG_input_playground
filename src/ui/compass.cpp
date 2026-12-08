#include "ui/compass.hpp"
#include "constants.hpp"
#include "input/input_state.hpp"
#include "raylib.h"
#include "raymath.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>

void Compass::update_layout(Vector2 center, float new_radius) {
    radius = new_radius;
    for (int i = 0; i < 9; ++i) {
        nodes[i].node_id = i + 1;
        nodes[i].light_intensity = 0.0F;
        // position calculation
        nodes[i].position.x = center.x + (node_offsets[i].x * radius);
        nodes[i].position.y = center.y + (node_offsets[i].y * radius);
    };
}
void Compass::draw_action_icons() {
    // Layout offsets so if multiple buttons are pressed at once, they fan out
    const float button_size = 24.0F;
    const float padding = 5.0F;
    const float scale = 0.25F;

    for (const auto& icon : active_icons) {
        // Calculate position based on where it spawned
        float draw_x = icon.position.x;
        float draw_y = icon.position.y;

        DrawTextureEx(action_textures[icon.button_id], {draw_x, draw_y}, 0.0F, scale,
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
    // static gray edges between nodes
    DrawRectangleLinesEx(bounds, 2.0F, RED);
    for (const auto& edge : static_edges) {
        Vector2 p1 = get_node(edge.origin).position;
        Vector2 p2 = get_node(edge.destination).position;
        DrawLineEx(p1, p2, 5.0F, Fade(DARKGRAY, 0.4F));
    }
    // green transition comet on direction change
    for (const auto& transition : transitions) {
        Vector2 start = get_node(transition.source).position;
        Vector2 end = get_node(transition.destination).position;
        draw_comet(start, end, transition.life, transition.trail_color);
    };
    // static gray nodes
    for (const auto& node : nodes) {
        DrawCircleV(node.position, 20.0F, DARKGRAY);
    };
    // draw the triangle thingy
    for (const auto& transition : transitions) {
        Vector2 start = get_node(transition.source).position;
        Vector2 end = get_node(transition.destination).position;
        draw_direction_indicator(start, end, transition.life, transition.trail_color);
    };
    // draw button texture or static circle over active node
    for (const auto& node : nodes) {
        if (node.light_intensity > 0.0F) {
            DrawCircleV(node.position, 20.0F + (4.0F * node.light_intensity), Fade(BLUE, node.light_intensity));
        };
    };
    draw_action_icons();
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
            Vector2 spawn_pos = get_node(state.active_direction).position;
            active_icons.push_back(ButtonIcon{
                i,
                spawn_pos,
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
