#pragma once
#include <deque>
#include <array>
#include <string>
#include <iostream>
#include "raylib.h"
#include "constants.hpp"
#include "input/input_state.hpp"

struct InputHistory {
  std::deque<InputRecord> records;
  int max_records = 12;
  Vector2 origin_point = {20.0F, 20.0F};
  float row_height = 70.0F;
  float row_width = 240.0F;
  std::array<Texture2D, 9> direction_textures;

  // this is experimental it will look better later on
  void load_textures();
  void unload_textures();
  
  // if current_state != records.front().state;
  void update(const InputState &current_state);
  void draw();
  };