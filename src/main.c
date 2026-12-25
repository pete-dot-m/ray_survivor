#include "config.h"
#include "game.h"
#include "raylib.h"
#include "ui/draw_text.h"
// #include "raymath.h
#include "types.h"
#include <float.h>

int main(void) {
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "2d Survival!");
  SetExitKey(KEY_NULL);
  SetTargetFPS(60); // Set our game to run at 60 frames-per-second

  global_font = LoadFontEx("assets/font/FSEX302.ttf", 32, 0, 250);

  GameState game_state = {0};
  game_reset(&game_state);

  bool should_close = false;
  while (!should_close) {
    if (WindowShouldClose() || game_state.phase == GAME_QUIT) {
      should_close = true;
    }
    // Detect window close button or ESC key
    float delta_time = GetFrameTime();
    game_update(&game_state, delta_time);

    // Draw
    BeginDrawing();
    ClearBackground(RAYWHITE);

    game_draw(&game_state);
    EndDrawing();
  }

  UnloadFont(global_font);
  // clean up and close
  CloseWindow(); // Close window and OpenGL context
  return 0;
}
