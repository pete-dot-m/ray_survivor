#include "core/config.h"
#include "raylib.h"
#include "raymath.h"
#include <float.h>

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
  float last_shot_time;
  bool is_invincible;
} Actor;

typedef struct Projectile {
  Vector2 position;
  Vector2 direction;
  float speed;
  float radius;
  Color color;
} Projectile;

typedef struct GameState {
  Actor player;
  Actor enemies[MAX_ENEMIES];
  int enemy_count;
  float enemy_spawn_timer;
  Projectile projectiles[MAX_ENEMIES];
  int projectile_count;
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

static Vector2 find_closest_enemy(GameState *game_state) {
  Actor *closest_enemy = nullptr;
  float distance_to_closest_enemy = FLT_MAX;
  for (int i = 0; i < game_state->enemy_count; i++) {
    float distance = Vector2Distance(game_state->player.position,
                                     game_state->enemies[i].position);
    if (distance < distance_to_closest_enemy) {
      closest_enemy = &game_state->enemies[i];
      distance_to_closest_enemy = distance;
    }
  }
  return closest_enemy ? closest_enemy->position : (Vector2){0, 0};
}

static void update_player(GameState *game_state, float delta_time) {
  Actor *player = &game_state->player;

  player->direction = get_player_movement_vector();
  Vector2 velocity = Vector2Scale(player->direction, game_state->player.speed);
  player->position = Vector2Add(game_state->player.position,
                                Vector2Scale(velocity, delta_time));
  update_actor_position(&game_state->player);

  // shoot?
  Vector2 closest_enemy_position = find_closest_enemy(game_state);
  player->last_shot_time += delta_time;
  if (player->last_shot_time >= PLAYER_BASE_FIRE_INTERVAL) {
    Projectile projectile = {.position = player->position,
                             .direction = Vector2Normalize(Vector2Subtract(
                                 closest_enemy_position, player->position)),
                             .speed = PLAYER_PROJECTILE_SPEED,
                             .radius = 5.0f,
                             .color = ORANGE};
    game_state->projectiles[game_state->projectile_count] = projectile;
    game_state->projectile_count++;

    player->last_shot_time = 0;
  }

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
static void remove_projectile(GameState *game_state, int index) {
  game_state->projectiles[index] =
      game_state->projectiles[game_state->projectile_count - 1];
  game_state->projectile_count--;
}

static void cull_dead_enemies(GameState *game_state) {
  for (int i = 0; i < game_state->enemy_count; i++) {
    if (game_state->enemies[i].hp <= 0) {
      game_state->enemies[i] = game_state->enemies[game_state->enemy_count - 1];
      game_state->enemy_count--;
      i--; // stay on the same index to check the swapped enemy
    }
  }
}

static void update_projectiles(GameState *game_state, float delta_time) {
  for (int i = 0; i < game_state->projectile_count; i++) {
    Projectile *projectile = &game_state->projectiles[i];
    Vector2 velocity = Vector2Scale(projectile->direction, projectile->speed);
    projectile->position =
        Vector2Add(projectile->position, Vector2Scale(velocity, delta_time));

    // remove projectiles that are out of bounds
    if (projectile->position.x < 0 || projectile->position.x > SCREEN_WIDTH ||
        projectile->position.y < 0 || projectile->position.y > SCREEN_HEIGHT) {
      remove_projectile(game_state, i);
      i--; // stay on the same index to check the swapped projectile
      continue;
    }

    // check for collisions with enemies
    for (int j = 0; j < game_state->enemy_count; j++) {
      Actor *enemy = &game_state->enemies[j];
      if (CheckCollisionCircles(projectile->position, projectile->radius,
                                enemy->position, enemy->radius)) {
        enemy->hp--;
        remove_projectile(game_state, i);
        i--; // stay on the same index to check the swapped projectile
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

static void update_enemies(GameState *game_state, float delta_time) {
  for (int i = 0; i < game_state->enemy_count; i++) {
    Actor *enemy = &game_state->enemies[i];
    enemy->direction = get_enemy_movement_vector(enemy, &game_state->player);
    Vector2 velocity = Vector2Scale(enemy->direction, enemy->speed);
    enemy->position =
        Vector2Add(enemy->position, Vector2Scale(velocity, delta_time));
    update_actor_position(enemy);
    for (int j = i + 1; j < game_state->enemy_count; j++) {
      // check for collisions with other enemies
      if (CheckCollisionCircles(enemy->position, enemy->radius,
                                game_state->enemies[j].position,
                                game_state->enemies[j].radius)) {
        // simple collision response: move the enemies apart
        Vector2 direction =
            Vector2Subtract(enemy->position, game_state->enemies[j].position);
        direction = Vector2Normalize(direction);
        float overlap =
            (enemy->radius + game_state->enemies[j].radius) -
            Vector2Distance(enemy->position, game_state->enemies[j].position);
        enemy->position =
            Vector2Add(enemy->position, Vector2Scale(direction, overlap / 2));
        game_state->enemies[j].position =
            Vector2Subtract(game_state->enemies[j].position,
                            Vector2Scale(direction, overlap / 2));
      }
    }
  }
}

static void draw_actor(Actor *actor) {
  DrawCircleV(actor->position, actor->radius, actor->color);

  // show enemy HP as text above the actor
  if (actor->type == ENEMY) {
    const char *hp = TextFormat("%d", actor->hp);
    int width = MeasureText(hp, HP_FONT_SIZE);
    int x = actor->position.x - ((float)width / 2);
    int y = actor->position.y - actor->radius - HP_FONT_SIZE - HP_FONT_PADDING;
    DrawText(hp, x, y, HP_FONT_SIZE, BLACK);
  }
}

static void draw_enemies(GameState *game_state) {
  for (int i = 0; i < game_state->enemy_count; i++) {
    draw_actor(&game_state->enemies[i]);
  }
}

static void draw_projectiles(GameState *game_state) {
  for (int i = 0; i < game_state->projectile_count; i++) {
    Projectile *projectile = &game_state->projectiles[i];
    DrawCircleV(projectile->position, projectile->radius, projectile->color);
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
      update_projectiles(&game_state, delta_time);
      cull_dead_enemies(&game_state);
      update_enemies(&game_state, delta_time);
    }

    // Draw
    BeginDrawing();
    ClearBackground(RAYWHITE);

    // draw enemy
    draw_enemies(&game_state);

    // draw player
    draw_actor(&game_state.player);
    draw_projectiles(&game_state);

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
