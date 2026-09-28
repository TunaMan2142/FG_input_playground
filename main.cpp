#include <iostream>
#include <bitset>
#include "raylib.h"
namespace dir {
	enum direction{UP = 0, DOWN = 1, LEFT = 2, RIGHT = 3};
	}

int main(){

  //		window parameters
  //-----------------------------------//
  const int window_height = 600;
  const int window_width = 800;
  InitWindow(window_width, window_height, "FG Input Reader");
  SetTargetFPS(60);
  //-----------------------------------//
  
  int gamepad = 0;
  //		main operation loop

  while (!WindowShouldClose()){
	// input check logic before drawing a frame
	std::bitset<4> pos;
	
	//	gamepad implementation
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





	BeginDrawing();
	ClearBackground(LIGHTGRAY);
	DrawText("7\t8\t9\n4\t5\t6\n1\t2\t3", 190, 200, 20, BLACK);
	EndDrawing();
  }
  CloseWindow();
  return 0;




}
