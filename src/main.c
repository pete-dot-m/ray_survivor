#include "config.h"
#include "game.h"
#include "raylib.h"
// #include "raymath.h
#include "types.h"
#include <float.h>

int main(void) {
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "2d Survival!");
  SetTargetFPS(60); // Set our game to run at 60 frames-per-second

  GameState game_state = {0};
  game_reset(&game_state);

  while (!WindowShouldClose()) {
    // Detect window close button or ESC key
    float delta_time = GetFrameTime();

    game_update(&game_state, delta_time);

    // Draw
    BeginDrawing();
    ClearBackground(RAYWHITE);

    game_draw(&game_state);

    EndDrawing();
  }

  // clean up and close
  CloseWindow(); // Close window and OpenGL context

  return 0;
}
