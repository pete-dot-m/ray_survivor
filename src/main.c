#include "raylib.h"
#include "raymath.h"

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720

#define PLAYER_SPEED 180.0f
#define PLAYER_RADIUS 20.0f

typedef struct Player {
  Vector2 position;
} Player;

static void update_player_position(Player *player, float delta_time) {

  bool right = IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT);
  bool left = IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT);
  bool up = IsKeyDown(KEY_W) || IsKeyDown(KEY_UP);
  bool down = IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN);
  Vector2 direction = {
      .x = right - left,
      .y = down - up,
  };
  direction = Vector2Normalize(direction);

  Vector2 velocity = Vector2Scale(direction, PLAYER_SPEED);
  player->position =
      Vector2Add(player->position, Vector2Scale(velocity, delta_time));

  // keep the player within the screen bounds
  if (player->position.x - PLAYER_RADIUS < 0)
    player->position.x = PLAYER_RADIUS;
  if (player->position.x + PLAYER_RADIUS > SCREEN_WIDTH)
    player->position.x = SCREEN_WIDTH - PLAYER_RADIUS;

  if (player->position.y - PLAYER_RADIUS < 0)
    player->position.y = PLAYER_RADIUS;
  if (player->position.y + PLAYER_RADIUS > SCREEN_HEIGHT)
    player->position.y = SCREEN_HEIGHT - PLAYER_RADIUS;
}

int main(void) {

  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "2d Survival!");
  SetTargetFPS(60); // Set our game to run at 60 frames-per-second

  Player player = {.position = {SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f}};

  while (!WindowShouldClose()) {
    // Update
    float delta_time = GetFrameTime();
    update_player_position(&player, delta_time);

    // Draw
    BeginDrawing();
    ClearBackground(RAYWHITE);

    // draw player
    DrawCircleV(player.position, PLAYER_RADIUS, BLUE);

    EndDrawing();
  }

  // clean up and close
  CloseWindow(); // Close window and OpenGL context

  return 0;
}
