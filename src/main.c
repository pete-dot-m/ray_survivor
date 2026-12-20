#include "raylib.h"

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 1024

#define PLAYER_SPEED 180.0f

typedef struct Player {
  Vector2 position;
} Player;

void update_player_position(Player *player, float deltaTime) {
  // process player input, normalized for diagonal movement
  float moveX = 0.0f;
  float moveY = 0.0f;

  if (IsKeyDown(KEY_D))
    moveX += PLAYER_SPEED * deltaTime;
  if (IsKeyDown(KEY_A))
    moveX -= PLAYER_SPEED * deltaTime;
  if (IsKeyDown(KEY_S))
    moveY += PLAYER_SPEED * deltaTime;
  if (IsKeyDown(KEY_W))
    moveY -= PLAYER_SPEED * deltaTime;

  // keep the player within the screen bounds
  player->position.x += moveX;
  if (player->position.x < 0)
    player->position.x = 0;
  if (player->position.x > SCREEN_WIDTH)
    player->position.x = SCREEN_WIDTH;

  player->position.y += moveY;
  if (player->position.y < 0)
    player->position.y = 0;
  if (player->position.y > SCREEN_HEIGHT)
    player->position.y = SCREEN_HEIGHT;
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
    DrawCircleV(player.position, 20.0f, BLUE);

    EndDrawing();
  }

  // clean up and close
  CloseWindow(); // Close window and OpenGL context

  return 0;
}
