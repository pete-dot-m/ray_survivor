#include "raylib.h"
#include "raymath.h"

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720

#define HP_FONT_SIZE 40
#define HP_FONT_COLOR RED
#define HP_FONT_PADDING 5

#define PLAYER_SPEED 180.0f
#define PLAYER_RADIUS 20.0f
#define PLAYER_COLOR BLUE
#define PLAYER_INITIAL_HP 5
#define PLAYER_INVINCIBILITY_TIME 0.75f
#define PLAYER_BLINK_PERIOD 0.1f
#define PLAYER_BLINK_DUTY_CYCLE PLAYER_BLINK_PERIOD / 2.0f

#define ENEMY_SPEED 55.0f
#define ENEMY_RADIUS 20.0f
#define ENEMY_COLOR RED
#define ENEMY_SPAWN_INTERVAL 1.5f
#define MAX_ENEMIES 10
#define ENEMY_INITIAL_HP 2
#define ENEMY_DAMAGE 1
#define ENEMY_MIN_SPAWN_DISTANCE 120.f

typedef enum { PLAYER, ENEMY } ActorType;

typedef struct Actor {
  ActorType type;
  Vector2 position;
  Vector2 direction;
  float speed;
  float radius;
  Color color;
  int hp;
  float last_hit_time;
  bool is_invincible;
} Actor;

typedef struct GameState {
  Actor player;
  Actor enemies[MAX_ENEMIES];
  int enemy_count;
  float enemy_spawn_timer;
} GameState;

static void update_actor_position(Actor *actor) {
  // keep the actor within the screen bounds
  if (actor->position.x - actor->radius < 0)
    actor->position.x = actor->radius;
  if (actor->position.x + actor->radius > SCREEN_WIDTH)
    actor->position.x = SCREEN_WIDTH - actor->radius;

  if (actor->position.y - actor->radius < 0)
    actor->position.y = actor->radius;
  if (actor->position.y + actor->radius > SCREEN_HEIGHT)
    actor->position.y = SCREEN_HEIGHT - actor->radius;
}

static Vector2 get_player_movement_vector() {
  bool right = IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT);
  bool left = IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT);
  bool up = IsKeyDown(KEY_W) || IsKeyDown(KEY_UP);
  bool down = IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN);
  Vector2 direction = {
      .x = right - left,
      .y = down - up,
  };
  direction = Vector2Normalize(direction);
  return direction;
}

static Vector2 get_enemy_movement_vector(Actor *enemy, Actor *player) {
  Vector2 direction = Vector2Subtract(player->position, enemy->position);
  return Vector2Normalize(direction);
}

static void update_player(GameState *game_state, float delta_time) {
  Actor *player = &game_state->player;

  player->direction = get_player_movement_vector();
  Vector2 velocity = Vector2Scale(player->direction, game_state->player.speed);
  player->position = Vector2Add(game_state->player.position,
                                Vector2Scale(velocity, delta_time));
  update_actor_position(&game_state->player);

  if (player->is_invincible) {
    player->last_hit_time += delta_time;
    float blink_phase = fmodf(player->last_hit_time, PLAYER_BLINK_PERIOD);
    player->color =
        (blink_phase < PLAYER_BLINK_DUTY_CYCLE) ? PLAYER_COLOR : WHITE;

    if (player->last_hit_time >= PLAYER_INVINCIBILITY_TIME) {
      player->is_invincible = false;
      player->last_hit_time = 0;
      player->color = PLAYER_COLOR;
    }
  } else {
    for (int i = 0; i < game_state->enemy_count; i++) {
      if (CheckCollisionCircles(player->position, game_state->player.radius,
                                game_state->enemies[i].position,
                                game_state->enemies[i].radius)) {
        player->hp -= ENEMY_DAMAGE;
        player->last_hit_time = 0;
        player->is_invincible = true;
        break;
      }
    }
  }
}

static bool spawn_enemy(GameState *game_state) {
  if (game_state->enemy_count >= MAX_ENEMIES) {
    return game_state->enemy_count;
  }

  Actor enemy = {.type = ENEMY,
                 .speed = ENEMY_SPEED,
                 .radius = ENEMY_RADIUS,
                 .color = ENEMY_COLOR,
                 .hp = ENEMY_INITIAL_HP,
                 .position = {0, 0}};

  int wall = GetRandomValue(0, 3);
  switch (wall) {
  case 0: // top wall
    enemy.position.x = GetRandomValue(enemy.radius, SCREEN_WIDTH);
    enemy.position.y = -enemy.radius;
    break;
  case 1: // right wall
    enemy.position.x = SCREEN_WIDTH + enemy.radius;
    enemy.position.y = GetRandomValue(enemy.radius, SCREEN_HEIGHT);
    break;
  case 2: // bottom wall
    enemy.position.x = GetRandomValue(enemy.radius, SCREEN_WIDTH);
    enemy.position.y = SCREEN_HEIGHT + enemy.radius;
    break;
  case 3: // left wall
  default:
    enemy.position.x = -enemy.radius;
    enemy.position.y = GetRandomValue(enemy.radius, SCREEN_HEIGHT);
    break;
  }

  // only let an enemy spawn if it's not too close
  if (Vector2Distance(enemy.position, game_state->player.position) >=
      ENEMY_MIN_SPAWN_DISTANCE) {
    game_state->enemies[game_state->enemy_count] = enemy;
    game_state->enemy_count++;
    return true;
  }

  return false;
}

static void update_enemy(Actor *enemy, Actor *player, float delta_time) {
  enemy->direction = get_enemy_movement_vector(enemy, player);
  Vector2 velocity = Vector2Scale(enemy->direction, enemy->speed);
  enemy->position =
      Vector2Add(enemy->position, Vector2Scale(velocity, delta_time));
  update_actor_position(enemy);
}

static void draw_actor(Actor *actor) {
  DrawCircleV(actor->position, actor->radius, actor->color);
  // add the direction indicttor
  Vector2 end = Vector2Add(actor->position, Vector2Scale(actor->direction, 30));
  DrawLineV(actor->position, end, GREEN);

  // show enemy HP as text above the actor
  if (actor->type == ENEMY) {
    const char *hp = TextFormat("%d", actor->hp);
    int width = MeasureText(hp, HP_FONT_SIZE);
    int x = actor->position.x - ((float)width / 2);
    int y = actor->position.y - actor->radius - HP_FONT_SIZE - HP_FONT_PADDING;
    DrawText(hp, x, y, HP_FONT_SIZE, BLACK);
  }
}

void show_game_over_screen() {
  const char *message = "Game Over! Press R to restart.";
  int width = MeasureText(message, HP_FONT_SIZE * 1.2);
  int x = SCREEN_WIDTH / 2 - width / 2;
  int y = SCREEN_HEIGHT / 2 - HP_FONT_SIZE;
  float padding = 10.0f;

  DrawRectangle(x - padding, y - padding, width + 2 * padding,
                HP_FONT_SIZE * 1.2 + 2 * padding, BLACK);
  DrawText(message, x, y, HP_FONT_SIZE * 1.2, RED);
}

void reset_game(GameState *game_state) {
  *game_state = (GameState){0};

  game_state->player =
      (Actor){.type = PLAYER,
              .position = {SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f},
              .speed = PLAYER_SPEED,
              .radius = PLAYER_RADIUS,
              .color = BLUE,
              .hp = PLAYER_INITIAL_HP};

  spawn_enemy(game_state);
}

int main(void) {
  GameState game_state = {0};

  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "2d Survival!");
  SetTargetFPS(60); // Set our game to run at 60 frames-per-second
  reset_game(&game_state);
  bool game_over = false;

  while (!WindowShouldClose()) {
    // Update
    float delta_time = GetFrameTime();

    if (game_state.player.hp <= 0) {
      game_over = true;
      // wait for the player to press R to restart
      if (IsKeyPressed(KEY_R)) {
        reset_game(&game_state);
        game_over = false;
        continue;
      }
    } else {
      if (game_state.enemy_count < MAX_ENEMIES) {
        game_state.enemy_spawn_timer += delta_time;
        if (game_state.enemy_spawn_timer >= ENEMY_SPAWN_INTERVAL) {
          spawn_enemy(&game_state);
          game_state.enemy_spawn_timer = 0;
        }
      }

      update_player(&game_state, delta_time);
      for (int i = 0; i < game_state.enemy_count; i++) {
        update_enemy(&game_state.enemies[i], &game_state.player, delta_time);
      }
    }
    // Draw
    BeginDrawing();
    ClearBackground(RAYWHITE);

    // draw enemy
    for (int i = 0; i < game_state.enemy_count; i++) {
      draw_actor(&game_state.enemies[i]);
    }

    // draw player
    draw_actor(&game_state.player);

    DrawText(TextFormat("HP: %d", game_state.player.hp), 10, 10, HP_FONT_SIZE,
             HP_FONT_COLOR);

    if (game_over) {
      show_game_over_screen();
    }

    EndDrawing();
  }

  // clean up and close
  CloseWindow(); // Close window and OpenGL context

  return 0;
}
